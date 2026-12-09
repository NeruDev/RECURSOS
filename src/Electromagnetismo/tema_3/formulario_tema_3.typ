// Dos tarjetas de proporción 13.97:10.8, lado a lado en una hoja carta apaisada.

#set page(
  width: 27.94cm,
  height: 21.59cm,
  margin: 4mm,
)

#set text(font: "Libertinus Serif", size: 5.3pt, fill: rgb("#0f172a"))
#set par(leading: 0.88em, spacing: 0.25em)

#let u(x) = box(text(fill: rgb("#64748b"))[\[#x\]])
#let sec(x) = block(above: 0.42em, below: 0.25em, sticky: true, text(weight: "bold", fill: rgb("#0f2747"), x))
#let nota(x) = text(size: 4.8pt, fill: rgb("#475569"), x)
#let aprox = box(text(size: 4.8pt, style: "italic", fill: rgb("#b45309"))[aprox.])
#let exacta = box(text(size: 4.8pt, style: "italic", fill: rgb("#0f766e"))[exacta])

#v(5.165cm)
#grid(columns: (13.53cm, 13.53cm), gutter: 0.8mm,
  block(
    width: 100%,
    height: 10.46cm,
    inset: 3mm,
    stroke: 0.5pt + black,
    breakable: false,
  )[
    #align(center)[
      #text(size: 7.6pt, weight: "bold", fill: rgb("#0f2747"))[
        Formulario práctico · Tema 3: Comunicaciones ópticas
      ]
    ]
    #v(2pt)
    #columns(3, gutter: 1.6mm)[
      #sec[1. Potencia y decibelios]
      #nota[En las expresiones logarítmicas, usa el valor numérico en la unidad indicada.] \
      $P_("dBm") = 10 log_10(P_("mW"))$ #u[dBm] #exacta \
      $P_("mW") = 10^(P_("dBm")/10)$ #u[mW] #exacta \
      $P_("dBm") = 10 log_10(P_(mu "W")) - 30$ #u[dBm] #exacta \
      $P_(mu "W") = 10^((P_("dBm") + 30)/10)$ #u[μW] #exacta \
      $A = 10 log_10(P_("in")/P_("out"))$ #u[dB] #exacta \
      #nota[$1 "mW" = 0 "dBm"$ · $50 mu "W" approx -13.01 "dBm"$ · $0.1 mu "W" = -40 "dBm"$]

      #sec[2. Presupuesto de potencia]
      $A_("disp") = P_("tx,dBm") - S_("rx,dBm") - M_s$ #u[dB] #exacta \
      $P_("rx,dBm") = P_("tx,dBm") - A_("total")$ #u[dBm] #exacta \
      $A_("total") + M_s <= P_("tx,dBm") - S_("rx,dBm")$ #u[dB] #exacta \
      $L_("max") = (A_("disp") - A_("fijas"))/alpha_f$ #u[km] #exacta \
      #nota[$S_("rx")$: sensibilidad mínima en dBm · $M_s$: margen en dB.]

      #colbreak()

      #sec[3. Enlace punto a punto]
      $A_("fibra") = alpha_f L_("ef")$ #u[dB] #exacta \
      $A_("fijas") = N_c A_c + N_e A_e$ #u[dB] #exacta \
      $A_("total") = alpha_f L_("ef") + N_c A_c + N_e A_e$ #u[dB] #exacta \
      $L_("ef") = L (1 + p_("exc")/100)$ #u[km] #exacta \
      $N_e = ceil(L_("ef")/L_("carrete")) - 1$ #u[empalmes] #aprox \
      #nota[
        $N_e$ supone bobinas consecutivas y no cuenta empalmes terminales.
        Si el ejercicio da el número de empalmes, usa ese dato.
      ]

      #sec[4. Red PON y splitters]
      $A_("PON") = alpha_f sum_i L_i + sum_j A_("splitter,j") + N_c A_c + N_e A_e$ #u[dB] #exacta \
      $P_("rx,dBm") = P_("tx,dBm") - A_("PON")$ #u[dBm] #exacta \
      $A_("split,ideal") = 10 log_10(N)$ #u[dB] #exacta \
      $A_("split,real") = A_("split,ideal") + A_("exceso")$ #u[dB] #aprox \
      $l_2 = (A_("disp") - A_("fijas") - alpha_f(l_1 + l_3))/alpha_f$ #u[km] #exacta \
      #nota[Incluye cada splitter, conector y empalme una sola vez. Usa la pérdida real de inserción si está disponible.]

      #colbreak()

      #sec[5. Atajos de calculadora]
      $10 log_10(0.05) = -13.01$ #u[dBm] \
      #nota[$50 mu "W" = 0.05 "mW"$]
      $10 log_10(0.0001) = -40$ #u[dBm] \
      #nota[$0.1 mu "W" = 0.0001 "mW"$]
      $10 log_10(8) = 9.03$ #u[dB] \
      #nota[Pérdida ideal 1:8]
      $10 log_10(32) = 15.05$ #u[dB] \
      #nota[Pérdida ideal 1:32]
      #nota[
        Duplicar potencia: $+3.01$ dB. Multiplicar por 10: $+10$ dB.
        Pérdida de 3 dB: queda aproximadamente la mitad.
      ]

      #sec[6. Ruta rápida]
      #nota[
        1–2: presupuesto disponible. 3 y 6: longitud efectiva y potencia
        transmisora requerida. 4: despeja $l_2$. 5: pérdidas PON y potencia
        recibida. Si falta un dato, declara el supuesto; no inventes valores.
      ]
    ]
  ],

  block(
    width: 100%,
    height: 10.46cm,
    inset: 3mm,
    stroke: 0.5pt + black,
    breakable: false,
  )[
    #align(center)[
      #text(size: 7.6pt, weight: "bold", fill: rgb("#0f2747"))[
        Variables y valores de referencia
      ]
    ]
    #v(2pt)
    #columns(2, gutter: 2mm)[
      #sec[7. Variables y unidades]
      #table(
        columns: (1.05fr, 2fr, 1.15fr),
        inset: 2pt,
        stroke: 0.3pt + rgb("#cbd5e1"),
        align: (left, left, left),
        [*Símbolo*], [*Nombre*], [*Unidad*],
        [$P_("tx")$], [Potencia transmitida], [dBm],
        [$P_("rx")$], [Potencia recibida], [dBm],
        [$S_("rx")$], [Sensibilidad mínima], [dBm],
        [$A_("total")$], [Atenuación total], [dB],
        [$A_("disp")$], [Atenuación disponible], [dB],
        [$M_s$], [Margen de seguridad], [dB],
        [$alpha_f$], [Atenuación de fibra], [dB/km],
        [$L, L_("ef")$], [Longitud nominal/efectiva], [km],
        [$p_("exc")$], [Exceso de cable], [%],
        [$L_("carrete")$], [Longitud de bobina], [km],
        [$N_c, A_c$], [N.º / pérdida de conectores], [adim. / dB],
        [$N_e, A_e$], [N.º / pérdida de empalmes], [adim. / dB],
        [$N$], [Salidas del splitter 1:$N$], [adim.],
        [$A_("splitter")$], [Pérdida del divisor], [dB],
      )

      #colbreak()

      #sec[8. Valores típicos de cálculo]
      #nota[Orientativos: prevalecen los datos del enunciado y la ficha técnica.]
      #table(
        columns: (1.5fr, 1fr, 2.2fr),
        inset: 2pt,
        stroke: 0.3pt + rgb("#cbd5e1"),
        align: (left, center, left),
        [*Parámetro*], [*Valor*], [*Uso / nota*],
        [Fibra MM, 850 nm], [3.0 dB/km], [Rango escolar 2.5–3.5],
        [Fibra SM, 1310 nm], [0.35 dB/km], [Referencia de ejercicios],
        [Fibra SM, 1490 nm], [0.25 dB/km], [GPON downstream],
        [Fibra SM, 1550 nm], [0.20 dB/km], [Baja atenuación],
        [Conector, $A_c$], [0.5 dB], [Conservador: 0.75 dB],
        [Empalme fusión, $A_e$], [0.10 dB], [Usual: 0.10–0.25 dB],
        [Margen, $M_s$], [3 dB], [Si no se indica, declarar],
        [Splitter 1:8 ideal / real], [9.03 / 10–10.5 dB], [$10 log_10(8)$ ideal],
        [Splitter 1:16 ideal / real], [12.04 / 13.5–14 dB], [$10 log_10(16)$ ideal],
        [Splitter 1:32 ideal / real], [15.05 / 16.5–17.5 dB], [$10 log_10(32)$ ideal],
      )
      #nota[
        La sensibilidad de ONU/OLT depende de la clase y el equipo. Para
        ejercicios puede indicarse $-21 "dBm"$; confírmala en la consigna
        o en la ficha técnica.
      ]
    ]
  ],
)
