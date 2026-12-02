/* ══════════════════════════════════════════════════════════════════════════════
 * BLOQUE PEDAGÓGICO INICIAL: CONTROL REMOTO BLUETOOTH DE CARRITO DIFERENCIAL
 * ══════════════════════════════════════════════════════════════════════════════
 *
 * 1. PROBLEMA:
 *    Diseñar e implementar el firmware en una placa ESP32 para controlar de forma
 *    inalámbrica un carrito de tracción diferencial (dos motores de corriente
 *    continua independientes y una rueda loca de apoyo). El sistema recibe
 *    comandos de caracteres ASCII desde una aplicación móvil mediante un módulo
 *    Bluetooth Classic HC-06 y traduce cada instrucción en señales digitales de
 *    dirección y modulación por ancho de pulso (PWM) hacia un puente H L298N.
 *
 * 2. FUNDAMENTOS TEÓRICOS:
 *    a) Comunicación Serie Asíncrona (UART - 8N1):
 *       El módulo HC-06 opera por defecto a una tasa de baudios B = 9600 bps,
 *       con trama 8N1 (1 bit de inicio, 8 bits de datos ASCII, sin paridad y
 *       1 bit de parada). El tiempo de transmisión por bit es:
 *           T_bit = 1 / 9600 s ≈ 104.17 µs
 *       Se emplea el periférico hardware UART2 (Serial2) de la ESP32 en los
 *       pines GPIO 16 (RX2) y GPIO 17 (TX2) para dejar libre el puerto UART0
 *       (USB) dedicado a programación y depuración.
 *
 *    b) Lógica de Conmutación del Puente H (L298N):
 *       Cada motor DC se controla mediante dos entradas lógicas de dirección
 *       (INx, INy) y una entrada de habilitación (ENx):
 *           • INx = HIGH (1), INy = LOW  (0) → Giro en sentido horario (avance).
 *           • INx = LOW  (0), INy = HIGH (1) → Giro en sentido antihorario (reversa).
 *           • INx = LOW  (0), INy = LOW  (0) → Paro libre (alta impedancia).
 *           • INx = HIGH (1), INy = HIGH (1) → Frenado electromagnético activo.
 *       Nota eléctrica: El L298N presenta una caída de tensión interna de
 *       ΔV_drop ≈ 1.4 V a 2.0 V, por lo que la tensión efectiva en bornes del
 *       motor es V_motor = V_bateria - ΔV_drop.
 *
 *    c) Modulación por Ancho de Pulso (PWM) de 8 bits:
 *       La función analogWrite() de Arduino-ESP32 utiliza por defecto una
 *       resolución de 8 bits, donde el ciclo de trabajo entero u ∈ [0, 255]
 *       (0 ≤ u ≤ 255) determina la fracción de tiempo encendido (D):
 *           D = (u / 255) × 100 %
 *       La tensión promedio entregada al motor resulta proporcional a D:
 *           V_prom = (u / 255) × (V_bateria - ΔV_drop)
 *
 *    d) Cinemática de Tracción Diferencial:
 *       • Avance rectilíneo:  Motor Izquierdo (+u) y Motor Derecho (+u).
 *       • Retroceso:          Motor Izquierdo (-u) y Motor Derecho (-u).
 *       • Giro a la izquierda: Motor Izquierdo (-u) y Motor Derecho (+u) (pivote).
 *       • Giro a la derecha:   Motor Izquierdo (+u) y Motor Derecho (-u) (pivote).
 *
 * 3. DESGLOSE PASO A PASO DE LA SOLUCIÓN:
 *    - Paso 1: Definir constantes de mapeo de pines para UART2 y el puente H.
 *    - Paso 2: Inicializar los puertos serie (USB a 115200 bps y HC-06 a
 *              9600 bps) y configurar los 6 pines del L298N como salidas.
 *    - Paso 3: Garantizar un estado inicial seguro manteniendo ambos motores
 *              detenidos al energizar la tarjeta.
 *    - Paso 4: Monitorear continuamente el búfer de recepción Serial2 en el
 *              bucle principal para capturar cada carácter enviado por el móvil.
 *    - Paso 5: Decodificar el carácter recibido mediante una estructura selectiva
 *              (switch-case) que actualiza el ciclo de trabajo PWM o ejecuta la
 *              maniobra de movimiento correspondiente.
 *
 * ══════════════════════════════════════════════════════════════════════════════ */

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 1: LIBRERÍAS Y DEPENDENCIAS
// ───────────────────────────────────────────────────────────────────────────────
// No se requieren bibliotecas externas adicionales: el núcleo oficial de ESP32
// para Arduino incluye de forma nativa el controlador HardwareSerial (Serial2)
// y el generador PWM en analogWrite().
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

// Pines de control para el Motor A (Lado Izquierdo del chasis)
const int PIN_HABILITACION_MOTOR_IZQUIERDO_ENA = 14; // Señal PWM (retirar jumper ENA)
const int PIN_DIRECCION_MOTOR_IZQUIERDO_IN1    = 27; // Control lógico 1 del Motor A
const int PIN_DIRECCION_MOTOR_IZQUIERDO_IN2    = 26; // Control lógico 2 del Motor A

// Pines de control para el Motor B (Lado Derecho del chasis)
const int PIN_HABILITACION_MOTOR_DERECHO_ENB   = 32; // Señal PWM (retirar jumper ENB)
const int PIN_DIRECCION_MOTOR_DERECHO_IN3      = 25; // Control lógico 1 del Motor B
const int PIN_DIRECCION_MOTOR_DERECHO_IN4      = 33; // Control lógico 2 del Motor B

// Límites de resolución PWM (8 bits: 2^8 - 1 = 255)
const int VALOR_PWM_MINIMO = 0;   // Ciclo de trabajo D = 0 % (motor apagado)
const int VALOR_PWM_MAXIMO = 255; // Ciclo de trabajo D = 100 % (potencia máxima)

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 3: VARIABLES GLOBALES
// ───────────────────────────────────────────────────────────────────────────────

// Almacena el ciclo de trabajo PWM vigente u ∈ [0, 255].
// Se inicializa en 200 (D ≈ 78.4 %) para ofrecer buen torque sin saturar la batería.
int ciclo_trabajo_pwm_actual = 200;

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 4: PROTOTIPOS DE FUNCIONES
// ───────────────────────────────────────────────────────────────────────────────
void decodificar_comando_bluetooth(char comando_ascii);
void aplicar_estados_puente_h(int estado_in1, int estado_in2, int potencia_pwm_izquierda,
                              int estado_in3, int estado_in4, int potencia_pwm_derecha);
void mover_carrito_adelante();
void mover_carrito_atras();
void girar_carrito_izquierda();
void girar_carrito_derecha();
void detener_motores_carrito();

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 5: CÓDIGO EJECUTABLE PRINCIPAL (SETUP Y LOOP)
// ───────────────────────────────────────────────────────────────────────────────

/**
 * Configura los periféricos de comunicación serie y los pines de salida GPIO.
 *
 * Propósito:
 *   Inicializar la interfaz UART0 (USB) para monitoreo en PC, habilitar la
 *   interfaz UART2 para escuchar al módulo Bluetooth HC-06 y establecer en LOW
 *   todas las líneas hacia el puente H L298N antes de iniciar la operación.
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

  // 3. Configuración de los pines del puente H L298N como salidas digitales
  pinMode(PIN_HABILITACION_MOTOR_IZQUIERDO_ENA, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_IZQUIERDO_IN1, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_IZQUIERDO_IN2, OUTPUT);

  pinMode(PIN_HABILITACION_MOTOR_DERECHO_ENB, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_DERECHO_IN3, OUTPUT);
  pinMode(PIN_DIRECCION_MOTOR_DERECHO_IN4, OUTPUT);

  // 4. Estado seguro de arranque: motores completamente detenidos
  detener_motores_carrito();

  Serial.println("Sistema listo. Esperando comandos Bluetooth del modulo HC-06...");
}

/**
 * Bucle principal de ejecución continua en la ESP32.
 *
 * Propósito:
 *   Verificar si existen bytes pendientes en el búfer de recepción del módulo
 *   HC-06 (Serial2), leer cada carácter de forma no bloqueante y delegar su
 *   interpretación a la función decodificadora.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void loop() {
  // Comprueba si hay al menos 1 byte disponible en la cola UART2 (available > 0)
  if (Serial2.available() > 0) {
    char caracter_comando_recibido = (char)Serial2.read();

    // Ignora caracteres de control de nueva línea (\r = 0x0D, \n = 0x0A)
    if (caracter_comando_recibido != '\r' && caracter_comando_recibido != '\n') {
      Serial.print("Comando ASCII recibido: ");
      Serial.println(caracter_comando_recibido);

      decodificar_comando_bluetooth(caracter_comando_recibido);
    }
  }
}

// ───────────────────────────────────────────────────────────────────────────────
// SECCIÓN 6: LISTA DE FUNCIONES (DECODIFICACIÓN Y CONTROL DE MOTORES)
// ───────────────────────────────────────────────────────────────────────────────

/**
 * Decodifica un carácter ASCII recibido por Bluetooth y ejecuta su acción.
 *
 * Propósito:
 *   Traducir el protocolo estándar de aplicaciones de control remoto Bluetooth
 *   (como Bluetooth RC Controller) hacia maniobras direccionales o ajustes de
 *   velocidad PWM discreta.
 *
 * Parámetros:
 *   comando_ascii (char): Carácter ASCII recibido desde el teléfono móvil.
 *                         - 'F' / 'f': Avanzar hacia adelante.
 *                         - 'B' / 'b': Retroceder hacia atrás.
 *                         - 'L' / 'l': Girar a la izquierda.
 *                         - 'R' / 'r': Girar a la derecha.
 *                         - 'S' / 's': Detener ambos motores.
 *                         - '0'..'9', 'q': Ajustar ciclo de trabajo PWM u ∈ [0, 255].
 *
 * Retorno:
 *   Ninguno (void).
 */
void decodificar_comando_bluetooth(char comando_ascii) {
  switch (comando_ascii) {
    // ── Maniobras de desplazamiento ──────────────────────────────────────────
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

    // ── Escalones discretos de velocidad PWM (u ∈ [0, 255]) ──────────────────
    case '0':
      ciclo_trabajo_pwm_actual = VALOR_PWM_MINIMO; // D = 0 %
      break;
    case '1':
      ciclo_trabajo_pwm_actual = 80;               // D ≈ 31.4 % (umbral mínimo de arranque)
      break;
    case '2':
      ciclo_trabajo_pwm_actual = 100;              // D ≈ 39.2 %
      break;
    case '3':
      ciclo_trabajo_pwm_actual = 120;              // D ≈ 47.1 %
      break;
    case '4':
      ciclo_trabajo_pwm_actual = 140;              // D ≈ 54.9 %
      break;
    case '5':
      ciclo_trabajo_pwm_actual = 160;              // D ≈ 62.7 %
      break;
    case '6':
      ciclo_trabajo_pwm_actual = 180;              // D ≈ 70.6 %
      break;
    case '7':
      ciclo_trabajo_pwm_actual = 200;              // D ≈ 78.4 %
      break;
    case '8':
      ciclo_trabajo_pwm_actual = 225;              // D ≈ 88.2 %
      break;
    case '9':
      ciclo_trabajo_pwm_actual = 240;              // D ≈ 94.1 %
      break;
    case 'q':
    case 'Q':
      ciclo_trabajo_pwm_actual = VALOR_PWM_MAXIMO; // D = 100 %
      break;

    default:
      // Cualquier otro carácter no definido en el protocolo se descarta sin alterar
      // el estado actual de los motores por seguridad.
      break;
  }
}

/**
 * Escribe de forma centralizada las señales lógicas y PWM en el puente H L298N.
 *
 * Propósito:
 *   Evitar duplicación de código en las funciones de maniobra aplicando en un
 *   solo punto los niveles lógicos de polaridad y los ciclos de trabajo PWM
 *   para ambos canales del driver L298N.
 *
 * Parámetros:
 *   estado_in1             (int): Nivel lógico (HIGH o LOW) para el pin IN1.
 *   estado_in2             (int): Nivel lógico (HIGH o LOW) para el pin IN2.
 *   potencia_pwm_izquierda (int): Ciclo de trabajo PWM u ∈ [0, 255] para ENA.
 *   estado_in3             (int): Nivel lógico (HIGH o LOW) para el pin IN3.
 *   estado_in4             (int): Nivel lógico (HIGH o LOW) para el pin IN4.
 *   potencia_pwm_derecha   (int): Ciclo de trabajo PWM u ∈ [0, 255] para ENB.
 *
 * Retorno:
 *   Ninguno (void).
 */
void aplicar_estados_puente_h(int estado_in1, int estado_in2, int potencia_pwm_izquierda,
                              int estado_in3, int estado_in4, int potencia_pwm_derecha) {
  // Polaridad del Motor Izquierdo (Canal A)
  digitalWrite(PIN_DIRECCION_MOTOR_IZQUIERDO_IN1, estado_in1);
  digitalWrite(PIN_DIRECCION_MOTOR_IZQUIERDO_IN2, estado_in2);

  // Polaridad del Motor Derecho (Canal B)
  digitalWrite(PIN_DIRECCION_MOTOR_DERECHO_IN3, estado_in3);
  digitalWrite(PIN_DIRECCION_MOTOR_DERECHO_IN4, estado_in4);

  // Aplicación de modulación PWM en las entradas de habilitación
  analogWrite(PIN_HABILITACION_MOTOR_IZQUIERDO_ENA, potencia_pwm_izquierda);
  analogWrite(PIN_HABILITACION_MOTOR_DERECHO_ENB, potencia_pwm_derecha);
}

/**
 * Impulsa ambos motores en sentido de avance rectilíneo.
 *
 * Propósito:
 *   Configurar ambos canales del L298N en polaridad directa (IN1=1, IN2=0 y
 *   IN3=1, IN4=0) con igual magnitud PWM para generar traslación hacia adelante.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void mover_carrito_adelante() {
  aplicar_estados_puente_h(
    HIGH, LOW, ciclo_trabajo_pwm_actual,
    HIGH, LOW, ciclo_trabajo_pwm_actual
  );
  Serial.println("Accion: Avanzando hacia adelante");
}

/**
 * Impulsa ambos motores en sentido de retroceso rectilíneo.
 *
 * Propósito:
 *   Invertir la polaridad en ambos canales del L298N (IN1=0, IN2=1 y
 *   IN3=0, IN4=1) manteniendo el ciclo de trabajo PWM actual.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void mover_carrito_atras() {
  aplicar_estados_puente_h(
    LOW, HIGH, ciclo_trabajo_pwm_actual,
    LOW, HIGH, ciclo_trabajo_pwm_actual
  );
  Serial.println("Accion: Retrocediendo hacia atras");
}

/**
 * Ejecuta un giro diferencial cerrado hacia la izquierda sobre el eje del chasis.
 *
 * Propósito:
 *   Hacer girar el motor izquierdo en reversa (IN1=0, IN2=1) y el motor derecho
 *   hacia adelante (IN3=1, IN4=0), generando un par de giro antihorario.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void girar_carrito_izquierda() {
  aplicar_estados_puente_h(
    LOW, HIGH, ciclo_trabajo_pwm_actual,
    HIGH, LOW, ciclo_trabajo_pwm_actual
  );
  Serial.println("Accion: Girando a la izquierda");
}

/**
 * Ejecuta un giro diferencial cerrado hacia la derecha sobre el eje del chasis.
 *
 * Propósito:
 *   Hacer girar el motor izquierdo hacia adelante (IN1=1, IN2=0) y el motor
 *   derecho en reversa (IN3=0, IN4=1), generando un par de giro horario.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void girar_carrito_derecha() {
  aplicar_estados_puente_h(
    HIGH, LOW, ciclo_trabajo_pwm_actual,
    LOW, HIGH, ciclo_trabajo_pwm_actual
  );
  Serial.println("Accion: Girando a la derecha");
}

/**
 * Detiene por completo ambos motores del carrito.
 *
 * Propósito:
 *   Establecer en 0 el ciclo de trabajo PWM (ENA = 0, ENB = 0) y colocar todas
 *   las entradas de dirección en LOW para dejar los motores en paro libre.
 *
 * Parámetros:
 *   Ninguno (void).
 *
 * Retorno:
 *   Ninguno (void).
 */
void detener_motores_carrito() {
  aplicar_estados_puente_h(
    LOW, LOW, VALOR_PWM_MINIMO,
    LOW, LOW, VALOR_PWM_MINIMO
  );
  Serial.println("Accion: Motores detenidos");
}