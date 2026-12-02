/* ══════════════════════════════════════════════════════════════════════════════
 * PRÁCTICA 1: DATO COMO FUENTE PRIMORDIAL PARA LA COMUNICACIÓN DIGITAL
 * Plataforma: ESP32-WROOM-32 (Framework Arduino ESP32)
 *
 * 1. PROBLEMA:
 *    Adquirir una magnitud física continua (posición angular de un potenciómetro),
 *    digitalizarla mediante un conversor analógico-digital (ADC), empaquetarla
 *    en una trama serial con detección de errores por suma de verificación
 *    (checksum), transmitirla vía UART y reconstruir la señal física en un
 *    actuador luminoso (LED) empleando modulación por ancho de pulso (PWM).
 *
 * 2. FUNDAMENTOS TEÓRICOS:
 *    - Conversión ADC (12 bits): Cuantiza el voltaje V_in ∈ [0, 3.3 V] en
 *      2^12 = 4096 niveles discretos con resolución ΔV = 3.3 / 4095 ≈ 0.806 mV.
 *    - Empaquetado y Checksum: Una palabra de 12 bits requiere 2 bytes (MSB y LSB).
 *      La suma de verificación módulo 256 garantiza integridad básica:
 *          Checksum = ( ∑ Byte_i ) mod 256  =  ( ∑ Byte_i ) & 0xFF
 *    - Transmisión Serial vs. Paralela: UART envía 1 bit tras otro por una sola
 *      línea (TX) con bits de inicio/parada (8N1), mientras que un bus paralelo
 *      requiere N líneas simultáneas más reloj.
 *    - PAM, PCM y PWM: El muestreo discretiza el tiempo (PAM); la cuantización y
 *      codificación binaria forman PCM; el ciclo de trabajo D ∈ [0%, 100%] del
 *      PWM ajusta el valor medio V_prom = V_CC × (D / 100) en el LED.
 *
 * 3. DESGLOSE PASO A PASO:
 *    - Paso 1: Configurar UART0 (115200 bps), UART2, resolución ADC (12 bits) y
 *              canal PWM (5 kHz, 8 bits de resolución).
 *    - Paso 2: Leer el voltaje analógico en GPIO 34 y calcular su equivalente en V.
 *    - Paso 3: Escalar el valor ADC [0..4095] a ciclo de trabajo PWM [0..255] y
 *              actualizar el brillo físico del LED en GPIO 25.
 *    - Paso 4: Construir la trama de 7 bytes [SOF, ID, MSB, LSB, PWM, CHK, EOF].
 *    - Paso 5: Validar integridad mediante verificación de checksum (con opción
 *              interactiva de inyección de error desde el Monitor Serial).
 *    - Paso 6: Visualizar en el Monitor Serial la comparación bit a bit entre
 *              transmisión serial UART y transmisión paralela simultánea.
 * ══════════════════════════════════════════════════════════════════════════════ */

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 1: LIBRERIAS Y DEPENDENCIAS
// ───────────────────────────────────────────────────────────────────────────────
#include <Arduino.h>

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 2: CONFIGURACIONES Y CONSTANTES
// ───────────────────────────────────────────────────────────────────────────────

// Pines de hardware en ESP32-WROOM-32
const uint8_t PIN_ENTRADA_POTENCIOMETRO = 34;  // ADC1_CH6 (solo entrada, seguro con Wi-Fi)
const uint8_t PIN_SALIDA_LED_PWM        = 25;  // Salida PWM hacia LED externo
const uint8_t PIN_UART2_RX              = 16;  // Recepcion binaria auxiliar UART2
const uint8_t PIN_UART2_TX              = 17;  // Transmision binaria auxiliar UART2

// Parametros de conversion ADC
const uint8_t  RESOLUCION_ADC_BITS      = 12;
const uint16_t VALOR_ADC_MAXIMO         = 4095; // 2^12 - 1
const float    VOLTAJE_REFERENCIA_ADC   = 3.30f;

// Parametros de modulacion PWM (Periferico LEDC)
const uint32_t FRECUENCIA_PWM_HZ        = 5000; // 5 kHz (evita parpadeo perceptible)
const uint8_t  RESOLUCION_PWM_BITS      = 8;    // 2^8 = 256 niveles (0 a 255)
const uint8_t  CANAL_LEDC_PWM           = 0;    // Canal interno para compatibilidad Core v2.x

// Parametros de interfaz serial UART y protocolo de trama
const uint32_t VELOCIDAD_UART_BAUDIOS   = 115200;
const uint8_t  BYTE_INICIO_TRAMA        = 0xAA; // 10101010 en binario (preambulo de sincronia)
const uint8_t  ID_NODO_TRANSMISOR       = 0x01; // Identificador del nodo sensor
const uint8_t  BYTE_FIN_TRAMA           = 0x55; // 01010101 en binario (delimitador final)
const uint8_t  LONGITUD_TRAMA_BYTES     = 7;

// Temporizacion no bloqueante para muestreo periodico
const uint32_t PERIODO_MUESTREO_MS      = 1000; // 1 muestra por segundo para lectura clara

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 3: VARIABLES GLOBALES
// ───────────────────────────────────────────────────────────────────────────────
uint32_t tiempo_ultimo_muestreo_ms      = 0;
uint32_t contador_tramas_enviadas       = 0;
bool     simular_error_bit_siguiente    = false;

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 4: LISTA DE FUNCIONES
// ───────────────────────────────────────────────────────────────────────────────

/**
 * @brief Calcula la suma de verificacion (checksum) de 8 bits de una trama.
 *
 * Aplica la suma aritmetica modulo 256 sobre los bytes de carga util
 * (identificador, bytes del ADC y ciclo de trabajo PWM).
 *
 * @param trama Arreglo de bytes que contiene la trama completa.
 * @return uint8_t Valor del checksum resultante en el rango [0x00, 0xFF].
 */
uint8_t calcularSumaVerificacion(const uint8_t trama[]) {
  uint16_t acumulador_suma = 0;

  // Se suman los indices 1, 2, 3 y 4 (ID, ADC_MSB, ADC_LSB, PWM_DUTY)
  for (uint8_t i = 1; i <= 4; i++) {
    acumulador_suma += trama[i];
  }

  // Operacion modulo 256 mediante mascara de bits
  return static_cast<uint8_t>(acumulador_suma & 0xFF);
}

/**
 * @brief Construye una trama serial estructurada de 7 bytes a partir del dato ADC.
 *
 * Formato de trama:
 * [0]: SOF (0xAA) | [1]: ID | [2]: ADC_MSB | [3]: ADC_LSB | [4]: PWM | [5]: CHK | [6]: EOF (0x55)
 *
 * @param valor_adc_12bits Lectura cruda del ADC en rango [0, 4095].
 * @param ciclo_trabajo_pwm Valor escalado de PWM en rango [0, 255].
 * @param trama_salida Arreglo de destino de 7 bytes donde se almacenara la trama.
 */
void construirTramaSerial(uint16_t valor_adc_12bits, uint8_t ciclo_trabajo_pwm, uint8_t trama_salida[]) {
  trama_salida[0] = BYTE_INICIO_TRAMA;
  trama_salida[1] = ID_NODO_TRANSMISOR;
  trama_salida[2] = static_cast<uint8_t>((valor_adc_12bits >> 8) & 0xFF); // 4 bits altos
  trama_salida[3] = static_cast<uint8_t>(valor_adc_12bits & 0xFF);        // 8 bits bajos
  trama_salida[4] = ciclo_trabajo_pwm;
  trama_salida[5] = calcularSumaVerificacion(trama_salida);
  trama_salida[6] = BYTE_FIN_TRAMA;
}

/**
 * @brief Verifica la integridad de una trama recibida comprobando delimitadores y checksum.
 *
 * @param trama Arreglo de 7 bytes a validar.
 * @return true Si los bytes de inicio/fin y la suma de verificacion son validos.
 * @return false Si existe corrupcion en los datos o error de sincronizacion.
 */
bool verificarTramaSerial(const uint8_t trama[]) {
  if (trama[0] != BYTE_INICIO_TRAMA || trama[6] != BYTE_FIN_TRAMA) {
    return false;
  }

  uint8_t checksum_recalculado = calcularSumaVerificacion(trama);
  return (checksum_recalculado == trama[5]);
}

/**
 * @brief Imprime un byte en formato binario exacto de 8 bits con ceros a la izquierda.
 *
 * @param dato_byte Byte que se desea representar en binario.
 */
void imprimirByteEnBinario(uint8_t dato_byte) {
  for (int8_t bit_pos = 7; bit_pos >= 0; bit_pos--) {
    Serial.print((dato_byte >> bit_pos) & 0x01);
  }
}

/**
 * @brief Muestra en el Monitor Serial la comparacion didactica entre transmision
 *        serial (bit a bit por un hilo) y paralela (8 hilos simultaneos).
 *
 * @param byte_datos Byte representativo de la senal cuantizada (PWM / PCM).
 */
void mostrarComparacionSerialVsParalelo(uint8_t byte_datos) {
  Serial.println("  [4] COMPARACION TRANSMISION SERIAL VS. PARALELA (1 BYTE = 8 BITS):");

  // Representacion Serial UART (1 linea TX, trama 8N1: Start + 8 bits LSB->MSB + Stop)
  Serial.print("      * SERIAL (1 pin TX, bit a bit en el tiempo): [Start:0] -> ");
  for (uint8_t bit_pos = 0; bit_pos < 8; bit_pos++) {
    Serial.print((byte_datos >> bit_pos) & 0x01);
    if (bit_pos < 7) {
      Serial.print("-");
    }
  }
  Serial.println(" -> [Stop:1]");

  // Representacion Paralela (8 pines simultaneos D7..D0 + 1 pin reloj CLK)
  Serial.print("      * PARALELO (8 pines D7..D0 simultaneos):     [");
  for (int8_t bit_pos = 7; bit_pos >= 0; bit_pos--) {
    Serial.print("D");
    Serial.print(bit_pos);
    Serial.print("=");
    Serial.print((byte_datos >> bit_pos) & 0x01);
    if (bit_pos > 0) {
      Serial.print(" | ");
    }
  }
  Serial.println("]");
}

/**
 * @brief Revisa comandos ingresados por el usuario en el Monitor Serial.
 *
 * Comando 'E' o 'e': Inyecta un error de 1 bit en la siguiente trama para
 * demostrar la deteccion de fallos mediante suma de verificacion.
 */
void procesarComandosMonitorSerial() {
  while (Serial.available() > 0) {
    char caracter_recibido = static_cast<char>(Serial.read());
    if (caracter_recibido == 'E' || caracter_recibido == 'e') {
      simular_error_bit_siguiente = true;
      Serial.println("\n>>> [AVISO] Inyeccion de error activada para la proxima trama <<<");
    }
  }
}

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 5: CODIGO EJECUTABLE / MAIN (SETUP Y LOOP)
// ───────────────────────────────────────────────────────────────────────────────

void setup() {
  // Inicializacion de UART0 (Monitor Serial USB) y UART2 (Salida binaria fisica)
  Serial.begin(VELOCIDAD_UART_BAUDIOS);
  Serial2.begin(VELOCIDAD_UART_BAUDIOS, SERIAL_8N1, PIN_UART2_RX, PIN_UART2_TX);

  // Configuracion de resolucion del conversor Analogico-Digital (12 bits)
  analogReadResolution(RESOLUCION_ADC_BITS);
  pinMode(PIN_ENTRADA_POTENCIOMETRO, INPUT);

  // Configuracion del periferico LEDC para PWM (compatible con ESP32 Core v2.x y v3.x)
  #if defined(ESP_ARDUINO_VERSION) && (ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0))
    ledcAttach(PIN_SALIDA_LED_PWM, FRECUENCIA_PWM_HZ, RESOLUCION_PWM_BITS);
  #else
    ledcSetup(CANAL_LEDC_PWM, FRECUENCIA_PWM_HZ, RESOLUCION_PWM_BITS);
    ledcAttachPin(PIN_SALIDA_LED_PWM, CANAL_LEDC_PWM);
  #endif

  delay(500);
  Serial.println("==========================================================================");
  Serial.println("  PRACTICA 1: DATO COMO FUENTE PRIMORDIAL PARA LA COMUNICACION DIGITAL");
  Serial.println("  Instruccion: Gire el potenciometro para variar ADC y brillo PWM.");
  Serial.println("  Envie 'E' en el Monitor Serial para simular corrupcion de bit en trama.");
  Serial.println("==========================================================================");
}

void loop() {
  procesarComandosMonitorSerial();

  uint32_t tiempo_actual_ms = millis();
  if (tiempo_actual_ms - tiempo_ultimo_muestreo_ms >= PERIODO_MUESTREO_MS) {
    tiempo_ultimo_muestreo_ms = tiempo_actual_ms;
    contador_tramas_enviadas++;

    // 1. Adquisicion analogica y conversion ADC (12 bits: 0 a 4095)
    uint16_t valor_adc_crudo = analogRead(PIN_ENTRADA_POTENCIOMETRO);
    float voltaje_analogico = (static_cast<float>(valor_adc_crudo) * VOLTAJE_REFERENCIA_ADC) / VALOR_ADC_MAXIMO;

    // 2. Cuantizacion a 8 bits y generacion de senal PWM para el LED fisico
    uint8_t ciclo_trabajo_pwm = static_cast<uint8_t>(map(valor_adc_crudo, 0, VALOR_ADC_MAXIMO, 0, 255));
    float porcentaje_ciclo_trabajo = (static_cast<float>(ciclo_trabajo_pwm) / 255.0f) * 100.0f;
    float voltaje_promedio_pwm = VOLTAJE_REFERENCIA_ADC * (porcentaje_ciclo_trabajo / 100.0f);

    #if defined(ESP_ARDUINO_VERSION) && (ESP_ARDUINO_VERSION >= ESP_ARDUINO_VERSION_VAL(3, 0, 0))
      ledcWrite(PIN_SALIDA_LED_PWM, ciclo_trabajo_pwm);
    #else
      ledcWrite(CANAL_LEDC_PWM, ciclo_trabajo_pwm);
    #endif

    // 3. Empaquetado de trama serial y calculo de suma de verificacion
    uint8_t trama_serial[LONGITUD_TRAMA_BYTES];
    construirTramaSerial(valor_adc_crudo, ciclo_trabajo_pwm, trama_serial);

    // Envio de la trama binaria pura por UART2 (GPIO 17)
    Serial2.write(trama_serial, LONGITUD_TRAMA_BYTES);

    // Simulacion opcional de ruido en el canal (inversion de 1 bit en ADC_LSB)
    if (simular_error_bit_siguiente) {
      trama_serial[3] ^= 0x04; // Altera el bit 2 del byte bajo del ADC
      simular_error_bit_siguiente = false;
    }

    // 4. Verificacion de integridad en el receptor simulado
    bool trama_es_integra = verificarTramaSerial(trama_serial);

    // 5. Despliegue estructurado de resultados en el Monitor Serial (UART0)
    Serial.println("--------------------------------------------------------------------------");
    Serial.print("MUESTRA #");
    Serial.println(contador_tramas_enviadas);

    Serial.print("  [1] CAPA FISICA -> ADC (12 bits): ");
    Serial.print(valor_adc_crudo);
    Serial.print(" / 4095  |  Voltaje V_in: ");
    Serial.print(voltaje_analogico, 3);
    Serial.println(" V");

    Serial.print("  [2] ACTUADOR LED -> PWM (8 bits): ");
    Serial.print(ciclo_trabajo_pwm);
    Serial.print(" / 255 (");
    Serial.print(porcentaje_ciclo_trabajo, 1);
    Serial.print(" %) | V_prom: ");
    Serial.print(voltaje_promedio_pwm, 2);
    Serial.println(" V");

    Serial.print("  [3] TRAMA SERIAL HEX [SOF ID MSB LSB PWM CHK EOF]: ");
    for (uint8_t i = 0; i < LONGITUD_TRAMA_BYTES; i++) {
      if (trama_serial[i] < 0x10) {
        Serial.print("0");
      }
      Serial.print(trama_serial[i], HEX);
      Serial.print(" ");
    }
    Serial.println();

    Serial.print("      Checksum calculado: 0x");
    if (calcularSumaVerificacion(trama_serial) < 0x10) {
      Serial.print("0");
    }
    Serial.print(calcularSumaVerificacion(trama_serial), HEX);
    Serial.print(" vs Recibido: 0x");
    if (trama_serial[5] < 0x10) {
      Serial.print("0");
    }
    Serial.print(trama_serial[5], HEX);
    Serial.print(" -> ESTADO: ");
    Serial.println(trama_es_integra ? "OK (TRAMA VALIDA)" : "ERROR DE CHECKSUM DETECTADO!");

    mostrarComparacionSerialVsParalelo(ciclo_trabajo_pwm);
  }
}