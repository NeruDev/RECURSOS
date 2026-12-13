// Formulario compacto de Electromagnetismo — Tema 4: Antenas.
// En las fórmulas, f está en Hz salvo que se indique MHz; longitudes en m.

#set page(
  width: 13.97cm,
  height: 10.8cm,
  margin: (x: 4mm, y: 4mm),
  background: rect(width: 100%, height: 100%, stroke: 0.5pt + black)
)

#set text(font: "Libertinus Serif", size: 5.3pt, fill: rgb("#0f172a"))
#set par(leading: 0.88em, spacing: 0.25em)

#let u(x) = box(text(fill: rgb("#64748b"))[\[#x\]])
#let sec(x) = block(above: 0.42em, below: 0.25em, sticky: true, text(weight: "bold", fill: rgb("#0f2747"), x))
#let nota(x) = text(size: 4.8pt, fill: rgb("#475569"), x)
#let aprox = box(text(size: 4.8pt, style: "italic", fill: rgb("#b45309"))[aprox.])

#align(center)[
  #text(size: 7.6pt, weight: "bold", fill: rgb("#0f2747"))[Formulario — Electromagnetismo (Tema 4: Antenas)]
]
#v(2pt)

#columns(3, gutter: 1.6mm)[
  #sec[4.1. Parámetros y características básicas]
  #v(6pt)
  $c approx 3 times 10^8$ #u[m/s] $quad eta_0 approx 120 pi approx 377$ #u[Ω] \
  $lambda = c/f$ #u[m] $quad k = 2 pi/lambda$ #u[rad/m] \
  $G_("lin") = eta D_0$ \
  $G_("dBi") = D_(0 "dBi") + 10 log_10(eta)$ \
  $G_("dB") = 10 log_10(G_("lin"))$ \
  $G_("lin") = 10^(G_("dB")/10)$ \
  #nota[$eta$: eficiencia total; $D_0$: directividad; $G$: ganancia lineal.]

  #v(3pt)

  #sec[4.2. Radiación]
  Campo lejano en espacio libre: \
  $S_("av") = P_t G_t/(4 pi r^2)$ #u[W/m²] \
  $U = r^2 S_("av") quad D(theta, phi) = 4 pi U/P_("rad")$ \
  #nota[$S_("av")$: densidad de potencia promedio; $U$: intensidad radiada.]
  
  #v(3pt)

  #sec[4.3. Dipolo elemental y de media onda]
  *Elemental ($d l << lambda$; corriente uniforme):* \
  $R_r = 80 pi^2 (d l/lambda)^2$ #u[Ω] \
  $D_0 = 1.5 approx 1.76$ #u[dBi]

  *Media onda:* \
  $L_("res") approx 0.475 lambda$ #aprox \
  $Z_a approx 73 + j 0$ #u[Ω] (resonante) \
  #nota[Para $L = 0.5 lambda$, un dipolo delgado puede tener $Z_a approx 73 + j 42.5$ #u[Ω]; la reactancia depende de la longitud y el grosor.] \
  $D_0 approx 1.64 approx 2.15$ #u[dBi]

  #v(3pt)

  #sec[4.4. Antenas especiales: Yagi-Uda]
  Arreglo parásito: 1 reflector, 1 excitado y $N - 2$ directores. \
  $G_("dB") approx 10 log_10(N) quad N approx ceil(10^(G_("dB")/10))$ \
  *Longitudes típicas:* \
  $L_R approx 0.50 lambda approx 150/f_("MHz")$ #u[m] \
  $L_E approx 0.475 lambda approx 142.5/f_("MHz")$ #u[m] \
  $L_(D 1) approx 0.45 lambda approx 135/f_("MHz")$ #u[m] \
  $S_("RE"), S_("ED1") approx 0.20 lambda quad S_("DD") approx 0.25 lambda$ \
  #nota[Separaciones típicas: $0.15 - 0.25 lambda$ (reflector/excitado y excitado/director); $0.20 - 0.35 lambda$ (directores). Reducir progresivamente la longitud de los directores.]

  #v(3pt)

  #sec[4.4. Reflector parabólico]
  #v(3pt)
  $G_("lin") = eta (pi D/lambda)^2 = 4 pi A_e/lambda^2$ \
  #v(6pt)
  $D = lambda/pi sqrt(G_("lin")/eta)$ #u[m] \
  #v(6pt)
  $A_p = pi D^2/4 quad A_e = eta A_p$ #u[m²] \
  #v(6pt)
  $c_p = D^2/(16 f_("focal")) quad tan(theta_0/2) = D/(4 f_("focal"))$ \
  #v(6pt)
  $"HPBW" approx 70 lambda/D quad "BWFN" approx 140 lambda/D$ #u[°] \
  #nota[Si se da $f_("focal")$ sin $D$, hace falta especificar o asumir $f_("focal")/D$; entonces $D = f_("focal")/(f_("focal")/D)$.]

  #v(3pt)

  #sec[4.4. Logoperiódica de dipolos (LPDA)]
  #v(6pt)
  $B = f_("max")/f_("min") quad B_s = B B_("ar")$ \
  $B_("ar") = 1.1 + 7.7(1 - tau)^2 cot(alpha)$ \
  $cot(alpha) = 4 sigma/(1 - tau)$ \
  $N = ceil(1 + ln(B_s)/ln(1/tau))$ \
  #v(6pt)
  $L_1 = lambda_("max")/2 = c/(2 f_("min"))$ \
  $L_n = tau^(n - 1) L_1 quad d_n = 2 sigma L_n$ \
  $R_1 = (L_1/2) cot(alpha) = (2 sigma L_1)/(1 - tau)$ \
  $L_("boom") = lambda_("max")/4 (1 - 1/B_s) cot(alpha)$ \
  #nota[$tau$: factor de escala; $sigma$: espaciamiento; $alpha$: semiángulo; $lambda_("max") = c/f_("min")$.]
  #nota[Carrel $(D_0: tau,sigma)$: 6.5 dBi $(0.79,0.135)$; 7.5 $(0.83,0.145)$; 8.5 $(0.87,0.155)$; 9.5 $(0.905,0.165)$.]

  #v(3pt)

  #sec[4.4. Helicoidal en modo normal]
  #v(6pt)
  Condición típica: $C <= 0.2 lambda$, $L <= 0.25 lambda$. \
  $C = pi D quad A = pi D^2/4 quad L = N S$ \
  $tan(alpha) = S/C quad L_w = N sqrt(C^2 + S^2)$ \
  $"AR" approx 2 S lambda/C^2$ \
  #nota[Para $"AR" = 1$: $S = C^2/(2 lambda)$.] \
  $D_0 approx 1.5 approx 1.76$ #u[dBi] $quad "HPBW" approx 90$ #u[°] \
  $R_r approx 80 pi^2 (L/lambda)^2$ #u[Ω] \
  #nota[Componente de dipolo axial con corriente uniforme; para corriente triangular, $R_r approx 20 pi^2 (L/lambda)^2$.]

  #colbreak()

  #sec[4.5. Adaptación de antenas]
  Coeficiente de reflexión (carga $Z_L$, línea $Z_0$): \
  $Gamma = (Z_L - Z_0)/(Z_L + Z_0)$ \
  #v(6pt)
  $"ROE" = (1 + abs(Gamma))/(1 - abs(Gamma))$ \
  Transformador de cuarto de onda, cargas reales positivas: \
  $Z_t = sqrt(Z_0 Z_L) quad l_t = lambda/4$ \
  #nota[$l_t = (2n+1)lambda/4$ también transforma en la frecuencia de diseño.]

  #v(3pt)

  #sec[4.6. Arreglos de antena]
  Factor de arreglo lineal uniforme de $N$ elementos: \
  $psi = k d cos(theta) + beta$ \
  $"AF" = sum_(n=0)^(N - 1) e^(j n psi) = e^(j(N - 1)psi/2) sin(N psi/2)/sin(psi/2)$ \
  $F_("total") = F_("elemento") dot "AF"$ \
  #nota[$d$: separación; $beta$: desfase progresivo; la convención de signo depende de la dirección elegida.]

  #v(3pt)

  #sec[4.7. Área efectiva y fórmula de transmisión de Friis]
  $A_e = (lambda^2 G_("lin"))/(4 pi) = eta A_p$ #u[m²] \
  $P_r = P_t G_t G_r (lambda/(4 pi r))^2$ \
  $P_(r "dBm") = P_(t "dBm") + G_(t "dBi") + G_(r "dBi") - 20 log_10(4 pi r/lambda)$ \
  #nota[Supuestos: espacio libre, campo lejano y polarización coincidente.]
]
