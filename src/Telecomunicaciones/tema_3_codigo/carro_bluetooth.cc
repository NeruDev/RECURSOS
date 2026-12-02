/* ══════════════════════════════════════════════════════════════════════════════
 * BLOQUE PEDAGÓGICO INICIAL: CONTROL REMOTO BLUETOOTH A MÁXIMA POTENCIA (ON/OFF)
 * ══════════════════════════════════════════════════════════════════════════════
 *
 * 1. PROBLEMA:
 *    Implementar el firmware en una placa ESP32 para controlar de forma
 *    inalámbrica un carrito de tracción diferencial (dos motores DC y una rueda
 *    loca) mediante comandos ASCII enviados desde un teléfono móvil a través de
 *    un módulo Bluetooth Classic HC-06. Al mantener colocados los jumpers de
 *    habilitación (ENA y ENB) en el puente H L298N, se prescinde de la modulación
 *    PWM para entregar el 100 % de la tensión disponible a los motores y
 *    maximizar su par de arranque.
 *
 * 2. FUNDAMENTOS TEÓRICOS:
 *    a) Comunicación Serie Asíncrona (UART - 8N1):
 *       El módulo HC-06 opera a B = 9600 bps con trama 8N1 (1 bit de inicio,
 *       8 bits de datos ASCII, sin paridad y 1 bit de parada). El periodo por
 *       bit es:
 *           T_bit = 1 / 9600 s ≈ 104.17 µs
 *       Se utiliza el periférico hardware UART2 (Serial2) de la ESP32 en los
 *       pines GPIO 16 (RX2) y GPIO 17 (TX2), dejando libre el puerto UART0 (USB).
 *
 *    b) Conmutación Digital Pura en el Puente H (L298N con Jumpers Puestos):
 *       Con los jumpers ENA y ENB conectados físicamente a la línea de +5 V en
 *       la placa del L298N, ambos puentes H permanecen habilitados en todo
 *       momento (D = 100 %). El control de cada motor depende exclusivamente de
 *       dos entradas digitales de polaridad (INx, INy):
 *           • INx = HIGH (1), INy = LOW  (0) → Giro en sentido horario (avance).
 *           • INx = LOW  (0), INy = HIGH (1) → Giro en sentido antihorario (reversa).
 *           • INx = LOW  (0), INy = LOW  (0) → Paro libre (motores desenergizados).
 *
 *    c) Aprovechamiento de Tensión y Par (Torque):
 *       El driver L298N introduce una caída de tensión interna ΔV_drop ≈ 1.4 V a
 *       2.0 V. Al eliminar el troceo PWM y operar a ciclo de trabajo completo,
 *       los motores reciben continuamente la tensión máxima efectiva:
 *           V_motor = V_bateria - ΔV_drop
 *       Esto evita que el par electromagnético (τ ∝ I_armadura) caiga por debajo
 *       del umbral de fricción estática de los motorreductores.
 *
 *    d) Cinemática de Tracción Diferencial:
 *       • Avance rectilíneo:    Motor Izquierdo (+V) y Motor Derecho (+V).
 *       • Retroceso rectilíneo: Motor Izquierdo (-V) y Motor Derecho (-V).
 *       • Giro a la izquierda:   Motor Izquierdo (-V) y Motor Derecho (+V).
 *       • Giro a la derecha:     Motor Izquierdo (+V) y Motor Derecho (-V).
 *
 * 3. DESGLOSE PASO A PASO DE LA SOLUCIÓN:
 *    - Paso 1: Definir las constantes de baudios y los 4 pines GPIO de dirección
 *              del L298N (sin pines PWM ENA/ENB) más los 2 pines de UART2.
 *    - Paso 2: Inicializar Serial (USB) y Serial2 (HC-06) en setup() y configurar
 *              los 4 pines de control del puente H como salidas digitales.
 *    - Paso 3: Asegurar que el carrito inicie completamente detenido (LOW en
 *              todas las entradas IN1..IN4).
 *    - Paso 4: Leer de forma continua cada carácter ASCII recibido por Serial2.
 *    - Paso 5: Ejecutar la maniobra correspondiente ('F', 'B', 'L', 'R', 'S') a
 *              plena potencia mediante conmutación digital directa.
 *
 * ══════════════════════════════════════════════════════════════════════════════ */

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 1: LIBRERÍAS Y DEPENDENCIAS
// ───────────────────────────────────────────────────────────────────────────────
// No se requieren bibliotecas externas: el núcleo de ESP32 para Arduino provee
// de forma nativa el controlador HardwareSerial (Serial2).
#include <Arduino.h>

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 2: CONFIGURACIONES Y DEFINICIONES DE HARDWARE
// ───────────────────────────────────────────────────────────────────────────────

// Parámetros de comunicación serie (UART)
const long VELOCIDAD_BAUDIOS_MONITOR_USB = 115200; // Puerto UART0 para depuración
const long VELOCIDAD_BAUDIOS_MODULO_HC06 = 9600;   // Puerto UART2 hacia el HC-06

// Pines asignados al periférico UART2 de la ESP32 (cruce TX ↔ RX obligatorio)
const int PIN_RECEPCION_BLUETOOTH_RX2   = 16; // Conectar al pin TXD del HC-06
const int PIN_TRANSMISION_BLUETOOTH_TX2 = 17; // Conectar al pin RXD del HC-06

// Pines de dirección para el Motor A (Lado Izquierdo del chasis)
// Nota: Dejar colocado el jumper ENA en el módulo L298N
const int PIN_DIRECCION_MOTOR_IZQUIERDO_IN1 = 27; // Control lógico 1 del Motor A
const int PIN_DIRECCION_MOTOR_IZQUIERDO_IN2 = 26; // Control lógico 2 del Motor A

// Pines de dirección para el Motor B (Lado Derecho del chasis)
// Nota: Dejar colocado el jumper ENB en el módulo L298N
const int PIN_DIRECCION_MOTOR_DERECHO_IN3   = 25; // Control lógico 1 del Motor B
const int PIN_DIRECCION_MOTOR_DERECHO_IN4   = 33; // Control lógico 2 del Motor B

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 3: PROTOTIPOS DE FUNCIONES
// ───────────────────────────────────────────────────────────────────────────────
void decodificar_comando_bluetooth(char comando_ascii);
void aplicar_estados_puente_h(int estado_in1, int estado_in2,
                              int estado_in3, int estado_in4);
void mover_carrito_adelante();
void mover_carrito_atras();
void girar_carrito_izquierda();
void girar_carrito_derecha();
void detener_motores_carrito();

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 4: CÓDIGO EJECUTABLE PRINCIPAL (SETUP Y LOOP)
// ───────────────────────────────────────────────────────────────────────────────

/**
 * Configura los periféricos de comunicación serie y los pines de salida GPIO.
 *
 * Propósito:
 *   Inicializar la interfaz UART0 (USB) para diagnóstico, habilitar UART2 para
 *   recibir tramas del módulo HC-06 y establecer en LOW las cuatro entradas de
 *   dirección del puente H L298N al encender el sistema.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void setup() {
  // 1. Inicialización del monitor serie por USB
  Serial.begin(VELOCIDAD_BAUDIOS_MONITOR_USB);

  // 2. Inicialización del puerto UART2 con formato 8N1 (8 bits, sin paridad, 1 stop)
  Serial2.begin(
    VELOCIDAD_BAUDIOS_MODULO_HC06,
    SERIAL_8N1,
    PIN_RECEPCION_BLUETOOTH_RX2,
    PIN_TRANSMISION_BLUETOOTH_TX2
  );

  // 3. Configuración de los 4 pines de dirección del L298N como salidas digitales
  pinMode(PIN_DIRECCION_MOTOR_IZQUIERDO_IN1, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_IZQUIERDO_IN2, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_DERECHO_IN3, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_DERECHO_IN4, OUTPUT);

  // 4. Estado seguro de arranque: motores completamente detenidos
  detener_motores_carrito();

  Serial.println("Sistema listo (modo maxima potencia). Esperando comandos del HC-06...");
}

/**
 * Bucle principal de ejecución continua en la ESP32.
 *
 * Propósito:
 *   Consultar de manera no bloqueante el búfer de recepción UART2 (Serial2),
 *   filtrar caracteres de salto de línea y delegar cada comando válido a la
 *   función decodificadora.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void loop() {
  if (Serial2.available() > 0) {
    char caracter_comando_recibido = (char)Serial2.read();

    // Filtra caracteres de retorno de carro y nueva línea (\r = 0x0D, \n = 0x0A)
    if (caracter_comando_recibido != '\r' && caracter_comando_recibido != '\n') {
      Serial.print("Comando ASCII recibido: ");
      Serial.println(caracter_comando_recibido);

      decodificar_comando_bluetooth(caracter_comando_recibido);
    }
  }
}

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 5: LISTA DE FUNCIONES (DECODIFICACIÓN Y CONTROL DE MOTORES)
// ───────────────────────────────────────────────────────────────────────────────

/**
 * Decodifica un carácter ASCII recibido por Bluetooth y ejecuta la maniobra.
 *
 * Propósito:
 *   Traducir los comandos direccionales enviados por la aplicación móvil hacia
 *   estados lógicos de plena potencia en el puente H L298N.
 *
 * Parámetros:
 *   comando_ascii (char): Carácter ASCII recibido desde el teléfono móvil.
 *                         - 'F' / 'f': Avanzar hacia adelante a máxima velocidad.
 *                         - 'B' / 'b': Retroceder hacia atrás a máxima velocidad.
 *                         - 'L' / 'l': Girar a la izquierda a máxima velocidad.
 *                         - 'R' / 'r': Girar a la derecha a máxima velocidad.
 *                         - 'S' / 's': Detener ambos motores.
 *
 * Retorno:
 *   Ninguno (void).
 */
void decodificar_comando_bluetooth(char comando_ascii) {
  switch (comando_ascii) {
    case 'F':
    case 'f':
      mover_carrito_adelante();
      break;

    case 'B':
    case 'b':
      mover_carrito_atras();
      break;

    case 'L':
    case 'l':
      girar_carrito_izquierda();
      break;

    case 'R':
    case 'r':
      girar_carrito_derecha();
      break;

    case 'S':
    case 's':
      detener_motores_carrito();
      break;

    default:
      // Ignora caracteres no reconocidos sin alterar el estado actual
      break;
  }
}

/**
 * Escribe de forma centralizada los niveles lógicos en el puente H L298N.
 *
 * Propósito:
 *   Aplicar simultáneamente las señales digitales de polaridad para el Motor A
 *   (izquierdo) y el Motor B (derecho).
 *
 * Parámetros:
 *   estado_in1 (int): Nivel lógico (HIGH o LOW) para el pin IN1.
 *   estado_in2 (int): Nivel lógico (HIGH o LOW) para el pin IN2.
 *   estado_in3 (int): Nivel lógico (HIGH o LOW) para el pin IN3.
 *   estado_in4 (int): Nivel lógico (HIGH o LOW) para el pin IN4.
 *
 * Retorno:
 *   Ninguno (void).
 */
void aplicar_estados_puente_h(int estado_in1, int estado_in2,
                              int estado_in3, int estado_in4) {
  // Polaridad del Motor Izquierdo (Canal A)
  digitalWrite(PIN_DIRECCION_MOTOR_IZQUIERDO_IN1, estado_in1);
  digitalWrite(PIN_DIRECCION_MOTOR_IZQUIERDO_IN2, estado_in2);

  // Polaridad del Motor Derecho (Canal B)
  digitalWrite(PIN_DIRECCION_MOTOR_DERECHO_IN3, estado_in3);
  digitalWrite(PIN_DIRECCION_MOTOR_DERECHO_IN4, estado_in4);
}

/**
 * Impulsa ambos motores hacia adelante a máxima potencia.
 *
 * Propósito:
 *   Establecer polaridad directa (IN1=1, IN2=0 e IN3=1, IN4=0) en ambos canales.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void mover_carrito_adelante() {
  aplicar_estados_puente_h(HIGH, LOW, HIGH, LOW);
  Serial.println("Accion: Avanzando hacia adelante (100 %)");
}

/**
 * Impulsa ambos motores en reversa a máxima potencia.
 *
 * Propósito:
 *   Invertir la polaridad (IN1=0, IN2=1 e IN3=0, IN4=1) en ambos canales.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void mover_carrito_atras() {
  aplicar_estados_puente_h(LOW, HIGH, LOW, HIGH);
  Serial.println("Accion: Retrocediendo hacia atras (100 %)");
}

/**
 * Ejecuta un giro diferencial cerrado hacia la izquierda a máxima potencia.
 *
 * Propósito:
 *   Activar el motor izquierdo en reversa (IN1=0, IN2=1) y el motor derecho
 *   hacia adelante (IN3=1, IN4=0).
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void girar_carrito_izquierda() {
  aplicar_estados_puente_h(LOW, HIGH, HIGH, LOW);
  Serial.println("Accion: Girando a la izquierda (100 %)");
}

/**
 * Ejecuta un giro diferencial cerrado hacia la derecha a máxima potencia.
 *
 * Propósito:
 *   Activar el motor izquierdo hacia adelante (IN1=1, IN2=0) y el motor
 *   derecho en reversa (IN3=0, IN4=1).
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void girar_carrito_derecha() {
  aplicar_estados_puente_h(HIGH, LOW, LOW, HIGH);
  Serial.println("Accion: Girando a la derecha (100 %)");
}

/**
 * Detiene por completo ambos motores del carrito.
 *
 * Propósito:
 *   Colocar en LOW todas las líneas de control (IN1..IN4) para dejar ambos
 *   motores en paro libre.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void detener_motores_carrito() {
  aplicar_estados_puente_h(LOW, LOW, LOW, LOW);
  Serial.println("Accion: Motores detenidos");
}