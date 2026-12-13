#set page(
  width: 27.94cm,
  height: 21.59cm,
  margin: 4mm,
)

#set text(font: "Libertinus Serif", size: 6.4pt, fill: rgb("#0f172a"))
#set par(leading: 1.28em, spacing: 0.18em)

#let sec(x) = block(
  above: 0.38em,
  below: 0.2em,
  sticky: true,
  text(weight: "bold", fill: rgb("#0f2747"), x),
)
#let nota(x) = text(size: 6.4pt, fill: rgb("#475569"), x)
#let eq(x) = [#x #linebreak()]
#let tarjeta(titulo, cuerpo) = block(
  width: 100%,
  height: 10.46cm,
  inset: 3mm,
  stroke: 0.5pt + black,
  breakable: false,
)[
  #align(center)[
    #text(size: 8pt, weight: "bold", fill: rgb("#0f2747"))[#titulo]
  ]
  #v(2pt)
  #cuerpo
]

#v(5.165cm)
#grid(columns: (13.53cm, 13.53cm), gutter: 0.8mm,
  tarjeta(
    "Electromagnetismo · Tema 1 · Series 1–5",
    [
      #columns(2, gutter: 2mm)[
        #sec[1. Onda plana y vectores]
        #eq[$epsilon_0=8.854 times 10^(-12)$ #text(size:6.4pt)[F/m]]
        #eq[$mu_0=4 pi times 10^(-7)$ #text(size:6.4pt)[H/m]]
        #eq[$c=1/sqrt(mu_0 epsilon_0) approx 3 times 10^8$ #text(size:6.4pt)[m/s]]
        #eq[$eta_0=sqrt(mu_0/epsilon_0)=120 pi approx 377$ #text(size:6.4pt)[Ω]]
        #eq[$epsilon=epsilon_r epsilon_0, quad mu=mu_r mu_0$]
        #eq[$omega=2 pi f, quad T=1/f$]
        #eq[$beta=2 pi/lambda, quad u=omega/beta, quad lambda=u/f$]
        #eq[$1 "MHz"=10^6 "Hz", quad 1 "GHz"=10^9 "Hz"$]
        #eq[$1 "mA/m"=10^(-3) "A/m", quad 1 "mm"=10^(-3) "m"$]
        #nota[$E_0$ es amplitud pico; $alpha$ en Np/m y $beta$ en rad/m.]
        #eq[$A(zeta)=E_0 e^(-alpha zeta)$]
        #eq[$bold(E)(zeta,t)=A(zeta) cos(Phi) bold(a)_E$]
        #eq[$Phi=omega t plus.minus beta zeta+phi_0$]
        #eq[$cos(omega t-beta zeta) arrow.r +bold(a)_zeta$]
        #eq[$cos(omega t+beta zeta) arrow.r -bold(a)_zeta$]
        #nota[El eje de propagación es la variable espacial ($x,y,z$); el signo de fase determina el sentido.]

        #sec[2. Casos sin y con pocas pérdidas]
        #nota[Sin pérdidas: $alpha=0$, $beta=omega sqrt(mu epsilon)$, $eta=sqrt(mu/epsilon)$.]
        #nota[Bajas pérdidas ($q<<1$):]
        #eq[$alpha approx (sigma/2)sqrt(mu/epsilon)$]
        #eq[$beta approx omega sqrt(mu epsilon)$]
        #eq[$eta approx sqrt(mu/epsilon)(1+j q/2), quad theta_eta approx q/2$]

        #colbreak()

        #sec[3. Fasor, campo magnético y polarización]
        #eq[$bold(E)_s=E_0 e^(-gamma zeta) bold(a)_E, quad gamma=alpha+j beta$]
        #eq[$A sin(omega t+phi) arrow.l.r A e^(j(phi-90 degree))$]
        #eq[$bold(a)_H=bold(a)_k times bold(a)_E, quad bold(a)_E=-bold(a)_k times bold(a)_H$]
        #eq[$bold(H)_s=(1/eta) bold(a)_k times bold(E)_s$]
        #eq[$bold(E)_s=-eta bold(a)_k times bold(H)_s$]
        #eq[$eta=abs(eta) angle theta_eta$]
        #eq[$H_0=E_0/abs(eta), quad E_0=H_0 abs(eta)$]
        #nota[$E$ adelanta a $H$ por $theta_eta$; al hallar $E$ desde $H$, suma ese ángulo. En medios sin pérdidas, $theta_eta=0$.]
        #nota[Componentes en fase: polarización lineal. Componentes ortogonales en cuadratura: elíptica; es circular si las amplitudes son iguales.]
        #eq[$abs(bold(E))=sqrt(E_x^2+E_y^2)$]

        #sec[4. Clasificación y dieléctricos]
        #eq[$q=sigma/(omega epsilon)=tan theta, quad theta_eta=1/2 arctan(q)$]
        #table(
          columns: (1.2fr, 1.8fr, 1fr),
          inset: 1.2pt,
          stroke: 0.3pt + rgb("#cbd5e1"),
          align: (left, left, center),
          [*Medio*], [*$q$*], [*$theta_eta$*],
          [Sin pérdidas], [$q=0$], [$0$],
          [Baja pérdida], [$0<q<0.01$], [$<0.29 degree$],
          [Disipativo], [$0.01<=q<=100$], [$0<theta_eta<45 degree$],
          [Buen conductor], [$q>100$], [aprox. $45 degree$],
        )
        #eq[$gamma=sqrt(j omega mu(sigma+j omega epsilon))=alpha+j beta$]
        #eq[$M=omega sqrt(mu epsilon/2), quad r=sqrt(1+q^2)$]
        #eq[$alpha=M sqrt(r-1)$]
        #v(3pt)
        #eq[$beta=M sqrt(r+1)$]
        #v(3pt)
        #eq[$eta=sqrt((j omega mu)/(sigma+j omega epsilon))$]
        #eq[$abs(eta)=sqrt(mu/epsilon)/(1+q^2)^(1/4)$]
        #eq[$u=omega/beta, quad delta=1/alpha, quad lambda=2 pi/beta$]
      ]
    ],
  ),
  tarjeta(
    "Propagación · Pérdidas · Potencia",
    [
      #columns(2, gutter: 2mm)[
        #sec[5. Despejes y corriente]
        #eq[$sigma=2 alpha beta/(omega mu)$]
        #eq[$epsilon=(beta^2-alpha^2)/(omega^2 mu)$]
        #eq[$epsilon_c=epsilon-j sigma/omega=epsilon(1-j q)$]
        #nota[Con fase de $eta$: $q=tan(2 theta_eta)$; $epsilon=mu/(abs(eta)^2 sqrt(1+q^2))$ y $sigma=q omega epsilon$.]
        #eq[$t=tan(theta_eta), quad q=2t/(1-t^2)$]
        #eq[$e^(-alpha d)=1-p/100$]
        #eq[$alpha=-ln(1-p/100)/d$]
        #eq[$A_("dB")=8.686 alpha d$]
        #eq[$abs(Delta phi)=beta abs(Delta zeta)$]
        #eq[$bold(J)_d=epsilon (partial bold(E))/(partial t)$]
        #eq[$bold(J)_("ds")=j omega epsilon bold(E)_s$]

        #v(4pt)
        #sec[6. Buen conductor y efecto pelicular]
        #eq[$sigma>>omega epsilon, quad alpha approx beta approx sqrt(pi f mu sigma)$]
        #eq[$gamma approx (1+j)sqrt(pi f mu sigma)$]
        #eq[$delta=1/sqrt(pi f mu sigma), quad R_s=1/(sigma delta)$]
        #eq[$u approx omega delta, quad lambda approx 2 pi delta$]
        #eq[$R_("cd")=l/(sigma pi a^2)$]
        #eq[$R_("ca") approx l/(2 pi a sigma delta)$]
        #eq[$delta approx a/2 arrow.r f approx 4/(pi mu sigma a^2)$]
        #eq[$t_("recubrimiento")=5 delta$]
        #nota[$R_("ca")$ y la frecuencia de igualdad se estiman suponiendo $delta<<a$.]

        #colbreak()

        #sec[7. Poynting y potencia]
        #eq[$bold(S)(t)=bold(E)(t) times bold(H)(t)$]
        #eq[$bold(S)_("prom")=1/2 Re{bold(E)_s times bold(H)_s^*}$]
        #eq[$abs(bold(S)_("prom"))=E_0^2/(2 abs(eta)) e^(-2 alpha zeta) cos(theta_eta)$]
        #eq[$P_("prom")=integral_S bold(S)_("prom") dot d bold(S)$]
        #nota[Superficie plana normal a la onda: $P_("prom")=abs(S_("prom")) A$.]
        #eq[$P_("prom")=pi V_0^2/eta ln(rho_2/rho_1)$]
        #nota[Coaxial sin pérdidas; $E=V_0/rho$, $H=E/eta$. Para $bold(S)(t)$ usa ambos campos en el mismo instante.]

        #sec[8. Incidencia normal]
        #eq[$Gamma=(eta_2-eta_1)/(eta_2+eta_1), quad tau=2 eta_2/(eta_2+eta_1)$]
        #eq[$s=(1+abs(Gamma))/(1-abs(Gamma))$]
        #nota[Onda hacia $+bold(a)_zeta$; medios sin pérdidas y $a_H=a_zeta times a_E$.]
        #eq[$E_("i,s")=E_("i0")e^(-j beta_1 zeta) bold(a)_E$]
        #eq[$H_("i,s")=(E_("i0")/eta_1)e^(-j beta_1 zeta) bold(a)_H$]
        #eq[$E_("r,s")=Gamma E_("i0")e^(+j beta_1 zeta) bold(a)_E$]
        #eq[$H_("r,s")=-Gamma E_("i0")/eta_1 e^(+j beta_1 zeta) bold(a)_H$]
        #eq[$E_("t,s")=tau E_("i0")e^(-j beta_2 zeta) bold(a)_E$]
        #eq[$H_("t,s")=tau E_("i0")/eta_2 e^(-j beta_2 zeta) bold(a)_H$]
        #nota[En el medio 1 suma incidente y reflejado: $E_1=E_i+E_r$, $H_1=H_i+H_r$.]
        #eq[$S_("t,prom")=(1-abs(Gamma)^2)S_("i,prom")$]
        #nota[Esta relación de potencia supone impedancias reales. Con fasores, $S_("prom")=1/2 Re(E_s times H_s^*)$.]
      ]
    ],
  ),
)
