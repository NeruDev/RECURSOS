/* ══════════════════════════════════════════════════════════════════════════════
 * PRÁCTICA 2: MULTIPLEXADO Y DEMULTIPLEXADO DE SEÑALES DIGITALES MEDIANTE TDM
 * Plataforma: ESP32-WROOM-32 (Framework Arduino ESP32)
 *
 * 1. PROBLEMA:
 *    Transmitir el estado lógico de 4 fuentes digitales independientes
 *    (D0 - Pulsador 0 hasta D3 - Pulsador 3) a través de un único medio físico
 *    compartido (Canal Común) y recuperar cada señal en su actuador destino
 *    correspondiente (LED 0 hasta LED 3), evidenciando el papel de las ranuras
 *    de tiempo (time slots) y la sincronización de trama.
 *
 * 2. FUNDAMENTOS TEÓRICOS:
 *    - Multiplexación por División de Tiempo (TDM): Técnica que asigna a cada
 *      canal i ∈ {0, 1, 2, 3} una fracción exclusiva del tiempo llamada time slot
 *      (T_slot) dentro de una trama periódica de duración T_trama:
 *          T_trama = T_sync + ∑_{i=0}^{3} T_slot  =  T_sync + 4 · T_slot
 *    - Relación de tasas binarias: Si cada canal se muestrea a frecuencia f_s,
 *      la tasa agregada en el canal común incluyendo el bit de sincronismo es:
 *          R_canal = (N_canales + 1) · f_s = 5 · f_s
 *    - Sincronización de trama: El receptor (DEMUX) requiere detectar la marca
 *      de inicio de trama (SYNC) para alinear su contador de ranuras con el
 *      transmisor (MUX); un desfase Δk ≠ 0 provoca conmutación errónea de canales.
 *
 * 3. DESGLOSE PASO A PASO:
 *    - Paso 1: Configurar pines de entrada con pull-up interno (D0..D3), salidas
 *              para indicadores (LED 0..3) y el enlace físico del canal común
 *              (GPIO 17 como salida TX del MUX y GPIO 16 como entrada RX del DEMUX).
 *    - Paso 2: Ejecutar una máquina de estados temporizada por millis() que divide
 *              cada trama TDM en 5 intervalos: [SYNC | TS0 | TS1 | TS2 | TS3].
 *    - Paso 3: En el intervalo SYNC, emitir un pulso de sincronismo que alinea
 *              el índice de recepción del DEMUX (salvo que se active fallo manual).
 *    - Paso 4: En cada ranura TS_k, el MUX lee D_k, coloca su bit en el canal
 *              común físico y el DEMUX lo captura para actualizar LED_k.
 *    - Paso 5: Permitir control interactivo por Monitor Serial ('R', 'L', 'F', 'S')
 *              para observar barrido lento y fallos de sincronización en vivo.
 * ══════════════════════════════════════════════════════════════════════════════ */

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 1: LIBRERIAS Y DEPENDENCIAS
// ───────────────────────────────────────────────────────────────────────────────
#include <Arduino.h>

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 2: CONFIGURACIONES Y CONSTANTES
// ───────────────────────────────────────────────────────────────────────────────

const uint8_t NUMERO_CANALES_TDM = 4;

// Arreglo de pines de entrada correspondientes a D0, D1, D2 y D3
const uint8_t PINES_PULSADORES_ENTRADA[NUMERO_CANALES_TDM] = {32, 33, 25, 26};

// Arreglo de pines de salida correspondientes a LED 0, LED 1, LED 2 y LED 3
const uint8_t PINES_LEDS_SALIDA[NUMERO_CANALES_TDM] = {18, 19, 21, 22};

// Pines que conforman el canal comun fisico mediante un puente en protoboard
const uint8_t PIN_CANAL_COMUN_TX    = 17; // Salida serializada del Multiplexor 4:1
const uint8_t PIN_CANAL_COMUN_RX    = 16; // Entrada hacia el Demultiplexor 1:4
const uint8_t PIN_LED_MONITOR_CANAL = 2;  // LED integrado para visualizar actividad

// Parametros de temporizacion de los intervalos de tiempo (Time Slots)
const uint32_t DURACION_SLOT_RAPIDO_MS = 5;   // 5 ms/slot -> 25 ms/trama (40 Hz)
const uint32_t DURACION_SLOT_LENTO_MS  = 400; // 400 ms/slot -> barrido visible
const uint32_t PERIODO_REPORTE_UART_MS = 1200;

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 3: VARIABLES GLOBALES
// ───────────────────────────────────────────────────────────────────────────────

// Estados de la trama TDM: 0 = Marca de Sincronismo, 1..4 = Ranuras TS0..TS3
uint8_t  indice_ranura_actual      = 0;
uint32_t duracion_slot_actual_ms   = DURACION_SLOT_RAPIDO_MS;
uint32_t tiempo_ultimo_slot_ms     = 0;
uint32_t tiempo_ultimo_reporte_ms  = 0;
uint32_t contador_tramas_tdm       = 0;

// Registros de estado para visualizacion en Monitor Serial
uint8_t  bits_transmitidos_mux[NUMERO_CANALES_TDM] = {0, 0, 0, 0};
uint8_t  bits_recuperados_demux[NUMERO_CANALES_TDM] = {0, 0, 0, 0};

// Variables de control de sincronizacion entre MUX y DEMUX
bool     sincronizacion_habilitada = true;
uint8_t  desfase_slots_receptor    = 0;

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 4: LISTA DE FUNCIONES
// ───────────────────────────────────────────────────────────────────────────────

/**
 * @brief Lee el estado logico de un pulsador de entrada con logica positiva.
 *
 * Dado que los pines usan resistencia pull-up interna (INPUT_PULLUP), un nivel
 * electrico LOW (0 V) indica que el pulsador esta presionado (bit = 1).
 *
 * @param indice_canal Numero de canal de entrada en el rango [0, 3].
 * @return uint8_t Devuelve 1 si el pulsador esta presionado, o 0 en reposo.
 */
uint8_t leerBitEntradaCanal(uint8_t indice_canal) {
  int nivel_electrico = digitalRead(PINES_PULSADORES_ENTRADA[indice_canal]);
  return (nivel_electrico == LOW) ? 1 : 0;
}

/**
 * @brief Actualiza las salidas fisicas de los LEDs segun los datos demultiplexados.
 *
 * @param estados_leds Arreglo de 4 elementos con el estado logico (0 o 1) de cada canal.
 */
void actualizarSalidasLeds(const uint8_t estados_leds[]) {
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    digitalWrite(PINES_LEDS_SALIDA[i], estados_leds[i] ? HIGH : LOW);
  }
}

/**
 * @brief Muestra en el Monitor Serial la estructura visual de la trama TDM actual,
 *        el estado del canal comun y la correspondencia entre entradas y salidas.
 */
void imprimirEstadoTramaSerial() {
  Serial.println("--------------------------------------------------------------------------");
  Serial.print("TRAMA TDM #");
  Serial.print(contador_tramas_tdm);
  Serial.print(" | T_slot: ");
  Serial.print(duracion_slot_actual_ms);
  Serial.print(" ms | Sincronismo: ");
  Serial.println(sincronizacion_habilitada ? "ACTIVO (Alineado)" : "PERDIDO (Desfase +1 slot)");

  // 1. Estado de las 4 fuentes de entrada (D0..D3)
  Serial.print("  Entradas Pulsadores [D0 D1 D2 D3]: ");
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    Serial.print(bits_transmitidos_mux[i]);
    Serial.print(" ");
  }
  Serial.println();

  // 2. Representacion temporal de la trama viajando por el Canal Comun
  Serial.print("  Canal Comun (Trama serializada):  [SYNC:1] -> ");
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    Serial.print("[TS");
    Serial.print(i);
    Serial.print(":");
    Serial.print(bits_transmitidos_mux[i]);
    Serial.print("]");
    if (i < NUMERO_CANALES_TDM - 1) {
      Serial.print(" -> ");
    }
  }
  Serial.println();

  // 3. Estado recuperado en las 4 salidas (LED 0..LED 3)
  Serial.print("  Salidas Demultiplexadas [LED0..3]:  ");
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    Serial.print(bits_recuperados_demux[i]);
    Serial.print(" ");
  }
  Serial.println();
}

/**
 * @brief Procesa los comandos recibidos desde el Monitor Serial para cambiar
 *        la velocidad de barrido o simular fallos de sincronizacion.
 */
void procesarComandosUsuario() {
  while (Serial.available() > 0) {
    char comando = static_cast<char>(Serial.read());

    if (comando == 'L' || comando == 'l') {
      duracion_slot_actual_ms = DURACION_SLOT_LENTO_MS;
      Serial.println("\n>>> [MODO LENTO] T_slot = 400 ms (observe el barrido secuencial) <<<");
    } else if (comando == 'R' || comando == 'r') {
      duracion_slot_actual_ms = DURACION_SLOT_RAPIDO_MS;
      Serial.println("\n>>> [MODO RAPIDO] T_slot = 5 ms (operacion en tiempo real) <<<");
    } else if (comando == 'F' || comando == 'f') {
      sincronizacion_habilitada = false;
      desfase_slots_receptor = 1;
      Serial.println("\n>>> [FALLO DE SINCRONISMO] Receptor desfasado 1 time slot! <<<");
    } else if (comando == 'S' || comando == 's') {
      sincronizacion_habilitada = true;
      desfase_slots_receptor = 0;
      Serial.println("\n>>> [SINCRONIZADO] Alineacion MUX-DEMUX restaurada correctamente <<<");
    }
  }
}

// ───────────────────────────────────────────────────────────────────────────────
// SECCION 5: CODIGO EJECUTABLE / MAIN (SETUP Y LOOP)
// ───────────────────────────────────────────────────────────────────────────────

void setup() {
  Serial.begin(115200);

  // Configurar los 4 pulsadores de entrada con resistencia pull-up interna
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    pinMode(PINES_PULSADORES_ENTRADA[i], INPUT_PULLUP);
  }

  // Configurar los 4 LEDs de salida del demultiplexor
  for (uint8_t i = 0; i < NUMERO_CANALES_TDM; i++) {
    pinMode(PINES_LEDS_SALIDA[i], OUTPUT);
    digitalWrite(PINES_LEDS_SALIDA[i], LOW);
  }

  // Configurar los pines del Canal Comun fisico (TX -> puente -> RX)
  pinMode(PIN_CANAL_COMUN_TX, OUTPUT);
  digitalWrite(PIN_CANAL_COMUN_TX, LOW);
  pinMode(PIN_CANAL_COMUN_RX, INPUT_PULLDOWN);
  pinMode(PIN_LED_MONITOR_CANAL, OUTPUT);

  delay(500);
  Serial.println("==========================================================================");
  Serial.println("  PRACTICA 2: MULTIPLEXADO Y DEMULTIPLEXADO DIGITAL MEDIANTE TDM");
  Serial.println("  Verifique puente fisico entre GPIO 17 (TX) y GPIO 16 (RX).");
  Serial.println("  Comandos Serial: [R] Rapido | [L] Lento | [F] Fallo Sync | [S] Sync OK");
  Serial.println("==========================================================================");
}

void loop() {
  procesarComandosUsuario();

  uint32_t tiempo_actual_ms = millis();

  // Avanzar al siguiente intervalo de tiempo (Time Slot) al cumplirse T_slot
  if (tiempo_actual_ms - tiempo_ultimo_slot_ms >= duracion_slot_actual_ms) {
    tiempo_ultimo_slot_ms = tiempo_actual_ms;

    if (indice_ranura_actual == 0) {
      // -----------------------------------------------------------------------
      // RANURA 0: PREAMBULO / PALABRA DE SINCRONIZACION DE TRAMA (SYNC)
      // -----------------------------------------------------------------------
      contador_tramas_tdm++;

      // El MUX envia un pulso de sincronizacion por el Canal Comun
      digitalWrite(PIN_CANAL_COMUN_TX, HIGH);
      digitalWrite(PIN_LED_MONITOR_CANAL, HIGH);
      delayMicroseconds(50);

      uint8_t pulso_sync_recibido = digitalRead(PIN_CANAL_COMUN_RX);

      // Si el enlace fisico esta conectado y el sincronismo activo, alinear DEMUX
      if (pulso_sync_recibido == HIGH && sincronizacion_habilitada) {
        desfase_slots_receptor = 0;
      }

      if (duracion_slot_actual_ms == DURACION_SLOT_LENTO_MS) {
        Serial.println("[TS_SYNC] Marca de inicio de trama enviada por Canal Comun");
      }

    } else {
      // -----------------------------------------------------------------------
      // RANURAS 1 a 4: TRANSMISION Y RECEPCION DE CANALES D0..D3 (TS0..TS3)
      // -----------------------------------------------------------------------
      uint8_t canal_tx = indice_ranura_actual - 1; // Indice 0..3

      // 1. Etapa MUX 4:1: Muestrear el pulsador correspondiente al turno actual
      uint8_t bit_canal_tx = leerBitEntradaCanal(canal_tx);
      bits_transmitidos_mux[canal_tx] = bit_canal_tx;

      // 2. Canal Comun: Colocar el bit en la linea fisica compartida
      digitalWrite(PIN_CANAL_COMUN_TX, bit_canal_tx ? HIGH : LOW);
      digitalWrite(PIN_LED_MONITOR_CANAL, bit_canal_tx ? HIGH : LOW);

      // Tiempo de estabilizacion de propagacion en el cable fisico
      delayMicroseconds(50);

      // 3. Etapa DEMUX 1:4: Leer el bit del Canal Comun y enrutarlo al LED destino
      uint8_t bit_canal_rx = (digitalRead(PIN_CANAL_COMUN_RX) == HIGH) ? 1 : 0;
      uint8_t canal_rx = (canal_tx + desfase_slots_receptor) % NUMERO_CANALES_TDM;

      bits_recuperados_demux[canal_rx] = bit_canal_rx;
      actualizarSalidasLeds(bits_recuperados_demux);

      if (duracion_slot_actual_ms == DURACION_SLOT_LENTO_MS) {
        Serial.print("  -> Turno TS");
        Serial.print(canal_tx);
        Serial.print(": D");
        Serial.print(canal_tx);
        Serial.print("=");
        Serial.print(bit_canal_tx);
        Serial.print(" via Canal Comun -> LED ");
        Serial.print(canal_rx);
        Serial.print("=");
        Serial.println(bit_canal_rx);
      }
    }

    // Incrementar ciclicamente el puntero de ranura: 0 (SYNC) -> 1 -> 2 -> 3 -> 4 -> 0
    indice_ranura_actual = (indice_ranura_actual + 1) % (NUMERO_CANALES_TDM + 1);
  }

  // En modo rapido, imprimir resumen estructurado periodicamente sin saturar UART
  if (duracion_slot_actual_ms == DURACION_SLOT_RAPIDO_MS &&
      (tiempo_actual_ms - tiempo_ultimo_reporte_ms >= PERIODO_REPORTE_UART_MS)) {
    tiempo_ultimo_reporte_ms = tiempo_actual_ms;
    imprimirEstadoTramaSerial();
  }
}