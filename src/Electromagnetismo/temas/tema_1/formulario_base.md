## 1. Constantes Fundamentales y Equivalencias

| Constante / Conversión | Símbolo | Valor para Examen |
| --- | --- | --- |
| **Permitividad del vacío** | $\varepsilon_o$ | $8.854 \times 10^{-12}\text{ F/m} \approx \dfrac{10^{-9}}{36\pi}\text{ F/m}$ |
| **Permeabilidad del vacío** | $\mu_o$ | $4\pi \times 10^{-7}\text{ H/m} \approx 1.257 \times 10^{-6}\text{ H/m}$ |
| **Velocidad de la luz en el vacío** | $c$ | $\dfrac{1}{\sqrt{\mu_o \varepsilon_o}} = 3 \times 10^8\text{ m/s}$ |
| **Impedancia intrínseca del vacío** | $\eta_o$ | $\sqrt{\dfrac{\mu_o}{\varepsilon_o}} = 120\pi\ \Omega \approx 377\ \Omega$ |
| **Frecuencia angular** | $\omega$ | $2\pi f\text{ (rad/s)}$ |
| **Conversión Nepers a Decibeles** | $\text{dB}$ | $1\text{ Np} = 20\log_{10}(e) \approx 8.686\text{ dB}$ |

---

## 2. Anatomía de las Ecuaciones Vectoriales (Extracción de Datos)

Para resolver cualquier problema a partir de la expresión de onda, separa la ecuación en sus **5 bloques funcionales**:

### A) Forma Instantánea (Dominio del Tiempo)

$$\mathbf{E}(\zeta, t) = \underbrace{E_0}_{\text{1. Amplitud}} \, \underbrace{e^{-\alpha \zeta}}_{\text{2. Atenuación}} \, \cos\Big(\underbrace{\omega t}_{\text{3. Frec.}} \;\underbrace{\mp \beta \zeta}_{\text{4. Fase y Eje}} + \phi_0\Big) \, \underbrace{\mathbf{a}_E}_{\text{5. Polarización}}$$

1. **Amplitud ($E_0$ o $H_0$):** Valor pico en $\zeta = 0$. Revisa siempre el prefijo al final del vector (ej. $\text{mA/m} \implies \times 10^{-3}$).
2. **Factor de atenuación ($e^{-\alpha \zeta}$):**
* Si **existe** exponencial real decreciente $\implies$ **Medio disipativo** y el coeficiente de $\zeta$ es $\alpha$ ($\text{Np/m}$).
* Si **no existe** exponencial ($\alpha = 0$) $\implies$ **Medio sin pérdidas** ($\sigma = 0$).


3. **Frecuencia angular ($\omega$):** Coeficiente que multiplica a $t$ ($\text{rad/s}$). De aquí extraes $f = \frac{\omega}{2\pi}$ y $T = \frac{2\pi}{\omega}$.
4. **Constante de fase ($\beta$) y Dirección de propagación ($\pm \mathbf{a}_\zeta$):**
* La variable espacial $\zeta \in \{x, y, z\}$ indica el **eje** de propagación.
* El coeficiente que multiplica a $\zeta$ es $\beta$ ($\text{rad/m}$).
* **Regla de signos (opuestos propagan hacia $+$):**
* $(\omega t - \beta \zeta) \implies$ Se propaga en **$+\mathbf{a}_\zeta$**.
* $(\omega t + \beta \zeta) \implies$ Se propaga en **$-\mathbf{a}_\zeta$**.




5. **Vector unitario de polarización ($\mathbf{a}_E$ o $\mathbf{a}_H$):** Indica la dirección en la que oscila el campo.
* Un solo vector unitario (ej. $\mathbf{a}_z$) $\implies$ **Polarización lineal** en $z$.
* Suma en fase (ej. $10\cos(\dots)(\mathbf{a}_y + \mathbf{a}_z)$) $\implies$ **Polarización lineal oblicua** (se resuelve como superposición de dos componentes).
* Componentes ortogonales desfasadas $90^\circ$ (ej. $50\cos(\dots)\mathbf{a}_y + 40\operatorname{sen}(\dots)\mathbf{a}_z$) $\implies$ **Polarización elíptica** (o circular si las amplitudes son iguales).



### B) Forma Fasorial (Dominio de la Frecuencia)

$$\mathbf{E}_s(\zeta) = E_0 e^{-\gamma \zeta}\,\mathbf{a}_E, \qquad \gamma = \alpha + j\beta$$

* **Conversión Tiempo $\leftrightarrow$ Fasor (referencia coseno):**
* $A \cos(\omega t + \theta) \;\longleftrightarrow\; A e^{j\theta} = A\angle\theta$
* $A \operatorname{sen}(\omega t + \theta) = A\cos(\omega t + \theta - 90^\circ) \;\longleftrightarrow\; A e^{j(\theta - 90^\circ)} = A\angle(\theta - 90^\circ)$



### C) Regla de la Mano Derecha y Desfase entre $\mathbf{E}$ y $\mathbf{H}$

Para hallar la dirección del campo faltante ($\mathbf{a}_k$ es el vector unitario de propagación):


$$\mathbf{a}_E \times \mathbf{a}_H = \mathbf{a}_k \quad \Longrightarrow \quad \mathbf{a}_H = \mathbf{a}_k \times \mathbf{a}_E \quad \Longrightarrow \quad \mathbf{a}_E = -\mathbf{a}_k \times \mathbf{a}_H$$

* **Ciclo rápido de producto cruz:** $\mathbf{a}_x \times \mathbf{a}_y = \mathbf{a}_z$, $\;\mathbf{a}_y \times \mathbf{a}_z = \mathbf{a}_x$, $\;\mathbf{a}_z \times \mathbf{a}_x = \mathbf{a}_y$ (en sentido inverso cambia el signo).
* **Relación temporal con impedancia compleja $\eta = \vert{}\eta\vert{}\angle\theta_\eta$:**
* En medios disipativos, **$\mathbf{E}$ siempre adelanta a $\mathbf{H}$ por un ángulo $\theta_\eta$**:

$$\mathbf{E} = E_0 e^{-\alpha \zeta} \cos(\omega t \mp \beta \zeta)\,\mathbf{a}_E \quad \Longrightarrow \quad \mathbf{H} = \frac{E_0}{\vert{}\eta\vert{}} e^{-\alpha \zeta} \cos(\omega t \mp \beta \zeta - \theta_\eta)\,\mathbf{a}_H$$


* Si el dato es $\mathbf{H}$ y pides $\mathbf{E}$, sumas $+\theta_\eta$:

$$\mathbf{H} = H_0 e^{-\alpha \zeta} \cos(\omega t \mp \beta \zeta)\,\mathbf{a}_H \quad \Longrightarrow \quad \mathbf{E} = H_0 \vert{}\eta\vert{} e^{-\alpha \zeta} \cos(\omega t \mp \beta \zeta + \theta_\eta)\,\mathbf{a}_E$$


* En medios **sin pérdidas**, $\theta_\eta = 0^\circ$ ($\mathbf{E}$ y $\mathbf{H}$ están en fase).



---

## 3. Clasificación del Medio y Ángulos de Pérdida

### Relación Crítica entre $\theta$ y $\theta_\eta$ (Trampa de Examen)

* **Tangente de pérdida del material:** $\tan\theta = \dfrac{\sigma}{\omega\varepsilon} = \dfrac{\varepsilon''}{\varepsilon'}$
* **Ángulo de la impedancia intrínseca ($\eta = \vert{}\eta\vert{}\angle\theta_\eta$):** $\theta_\eta = \dfrac{\theta}{2} \;\Longleftrightarrow\; \tan(2\theta_\eta) = \dfrac{\sigma}{\omega\varepsilon}$

| Tipo de Medio | Criterio ($\tan\theta = \frac{\sigma}{\omega\varepsilon}$) | Ángulo $\theta_\eta$ |
| --- | --- | --- |
| **Medio sin pérdidas** | $\sigma = 0$ (o $\frac{\sigma}{\omega\varepsilon} \ll 1$, típicamente $< 0.01$) | $0^\circ$ |
| **Dieléctrico disipativo** | $0.01 \le \frac{\sigma}{\omega\varepsilon} \le 100$ | $0^\circ < \theta_\eta < 45^\circ$ |
| **Buen conductor** | $\frac{\sigma}{\omega\varepsilon} \gg 1$ (típicamente $> 100$) | $\approx 45^\circ$ |

---

## 4. Fórmulas Maestras por Tipo de Medio

| Parámetro | Medio Sin Pérdidas ($\sigma = 0$) | Dieléctrico Disipativo (General) | Buen Conductor ($\sigma \gg \omega\varepsilon$) |
| --- | --- | --- | --- |
| **Constante de atenuación ($\alpha$)** | $0$ | $\omega \sqrt{\dfrac{\mu\varepsilon}{2} \left[\sqrt{1 + \left(\dfrac{\sigma}{\omega\varepsilon}\right)^2} - 1\right]}$ | $\sqrt{\pi f \mu \sigma} = \sqrt{\dfrac{\omega\mu\sigma}{2}}$ |
| **Constante de fase ($\beta$)** | $\omega\sqrt{\mu\varepsilon} = \dfrac{\omega}{c}\sqrt{\mu_r \varepsilon_r}$ | $\omega \sqrt{\dfrac{\mu\varepsilon}{2} \left[\sqrt{1 + \left(\dfrac{\sigma}{\omega\varepsilon}\right)^2} + 1\right]}$ | $\sqrt{\pi f \mu \sigma} = \alpha$ |
| **Constante de propagación ($\gamma$)** | $j\beta$ | $\alpha + j\beta = \sqrt{j\omega\mu(\sigma + j\omega\varepsilon)}$ | $(1 + j)\sqrt{\pi f \mu \sigma}$ |
| **Impedancia intrínseca ($\eta$)** | $\sqrt{\dfrac{\mu}{\varepsilon}} = \eta_o \sqrt{\dfrac{\mu_r}{\varepsilon_r}}$ | $\sqrt{\dfrac{j\omega\mu}{\sigma + j\omega\varepsilon}} = \dfrac{\sqrt{\mu/\varepsilon}}{\left[1 + \left(\frac{\sigma}{\omega\varepsilon}\right)^2\right]^{1/4}} \angle\theta_\eta$ | $\sqrt{\dfrac{\omega\mu}{\sigma}}\angle 45^\circ = \dfrac{1 + j}{\sigma\delta}$ |
| **Velocidad de fase ($u$)** | $\dfrac{1}{\sqrt{\mu\varepsilon}} = \dfrac{c}{\sqrt{\mu_r \varepsilon_r}}$ | $\dfrac{\omega}{\beta}$ | $\dfrac{\omega}{\beta} = \omega\delta = \sqrt{\dfrac{2\omega}{\mu\sigma}}$ |
| **Longitud de onda ($\lambda$)** | $\dfrac{u}{f} = \dfrac{2\pi}{\beta}$ | $\dfrac{2\pi}{\beta}$ | $2\pi\delta$ |
| **Profundidad pelicular ($\delta$)** | $\infty$ | $\dfrac{1}{\alpha}$ | $\dfrac{1}{\sqrt{\pi f \mu \sigma}}$ |

### Fórmulas Inversas Frecuentes (Series 1, 3 y 4)

* **Permitividad compleja:** $\varepsilon_c = \varepsilon' - j\varepsilon'' = \varepsilon - j\dfrac{\sigma}{\omega} = \varepsilon_o\varepsilon_r\left(1 - j\tan\theta\right)$
* **Despeje de $\sigma$ conociendo $\beta$ y $\alpha$:** $\sigma = \dfrac{2\alpha\beta}{\omega\mu}$
* **Despeje de $\varepsilon$ conociendo $\beta$ y $\alpha$:** $\varepsilon = \dfrac{\beta^2 - \alpha^2}{\omega^2\mu}$
* **Atenuación a partir de reducción porcentual ($p\%$ en distancia $d$):**

$$e^{-\alpha d} = 1 - \frac{p}{100} \quad \Longrightarrow \quad \alpha = -\frac{\ln(1 - p/100)}{d}$$


* **Pérdida en decibeles en una distancia $d$:**

$$\text{Pérdida (dB)} = 20\log_{10}\left(e^{\alpha d}\right) = 8.686\,\alpha d$$


* **Desfase espacial entre dos puntos separados por $\Delta \zeta$:**

$$\Delta\phi = \beta\,\Delta\zeta\text{ (rad)}$$



---

## 5. Corriente de Desplazamiento y Efecto Pelicular en Conductores

* **Densidad de corriente de desplazamiento ($\mathbf{J}_d$):**

$$\mathbf{J}_d = \frac{\partial \mathbf{D}}{\partial t} = \varepsilon \frac{\partial \mathbf{E}}{\partial t} \quad \text{(en fasores: } \mathbf{J}_{ds} = j\omega\varepsilon \mathbf{E}_s\text{)}$$


* **Resistencia en CD vs. CA en cable cilíndrico (radio $a$, longitud $l$):**
* **Resistencia CD:** $R_{\text{cd}} = \dfrac{l}{\sigma S} = \dfrac{l}{\sigma \pi a^2}$
* **Resistencia CA ($\delta \ll a$):** $R_{\text{ca}} = \dfrac{l}{\sigma S_{\text{ef}}} \approx \dfrac{l}{\sigma (2\pi a \delta)}$
* **Frecuencia donde $R_{\text{cd}} = R_{\text{ca}}$:** Ocurre cuando $\delta = \dfrac{a}{2} \implies f = \dfrac{4}{\pi \mu \sigma a^2}$


* **Grosor mínimo de recubrimiento conductor en guías de onda:** $t_{\min} = 5\delta$

---

## 6. Vector de Poynting y Potencia Electromagnética

* **Vector de Poynting instantáneo ($\text{W/m}^2$):**

$$\mathcal{P}(\zeta, t) = \mathbf{E}(\zeta, t) \times \mathbf{H}(\zeta, t)$$



*(Recuerda: $\operatorname{sen}^2 x = \frac{1}{2}(1 - \cos 2x)$ y $\cos^2 x = \frac{1}{2}(1 + \cos 2x)$).*
* **Vector de Poynting promedio temporal ($\text{W/m}^2$):**

$$\mathcal{P}_{\text{prom}} = \frac{1}{2}\operatorname{Re}\left(\mathbf{E}_s \times \mathbf{H}_s^*\right) = \frac{E_0^2}{2\vert{}\eta\vert{}} e^{-2\alpha \zeta} \cos\theta_\eta\,\mathbf{a}_k = \frac{1}{2} H_0^2 \vert{}\eta\vert{} e^{-2\alpha \zeta} \cos\theta_\eta\,\mathbf{a}_k$$


* **Potencia promedio total que atraviesa una superficie $S$ ($\text{W}$):**

$$P_{\text{prom}} = \int_S \mathcal{P}_{\text{prom}} \cdot d\mathbf{S}$$


* **Superficie rectangular plana** (ej. $\zeta = \text{cte}$, $y_1 < y < y_2$, $z_1 < z < z_2$):

$$P_{\text{prom}} = \vert{}\mathcal{P}_{\text{prom}}(\zeta)\vert{} \cdot (y_2 - y_1)(z_2 - z_1)$$


* **Superficie anular coaxial** ($\rho_1 < \rho < \rho_2$, $0 < \phi < 2\pi$ con onda TEM $\mathbf{E} = \frac{V_0}{\rho}\operatorname{sen}(\omega t - \beta z)\mathbf{a}_\rho$):

$$P_{\text{prom}} = \int_0^{2\pi}\int_{\rho_1}^{\rho_2} \frac{V_0^2}{2\eta \rho^2}\,\rho\,d\rho\,d\phi = \frac{\pi V_0^2}{\eta} \ln\left(\frac{\rho_2}{\rho_1}\right)$$





---

## 7. Incidencia Normal en Frontera Plana (Medio 1 $\to$ Medio 2 en $\zeta = 0$)

* **Coeficiente de reflexión ($\Gamma$) y transmisión ($\tau$):**

$$\Gamma = \frac{\eta_2 - \eta_1}{\eta_2 + \eta_1}, \qquad \tau = 1 + \Gamma = \frac{2\eta_2}{\eta_2 + \eta_1}$$


* **Razón de Onda Estacionaria (ROE / VSWR, $s$):**

$$s = \frac{1 + \vert{}\Gamma\vert{}}{1 - \vert{}\Gamma\vert{}}$$


* **Ecuaciones de los campos (onda incidente propagándose en $+\mathbf{a}_\zeta$):**
* **Incidente (Medio 1):**

$$\mathbf{E}_i = E_{i0}\cos(\omega t - \beta_1 \zeta)\,\mathbf{a}_E, \qquad \mathbf{H}_i = \frac{E_{i0}}{\eta_1}\cos(\omega t - \beta_1 \zeta)\,(\mathbf{a}_\zeta \times \mathbf{a}_E)$$


* **Reflejado (Medio 1, viaja en $-\mathbf{a}_\zeta$):**

$$\mathbf{E}_r = \Gamma E_{i0}\cos(\omega t + \beta_1 \zeta)\,\mathbf{a}_E, \qquad \mathbf{H}_r = -\frac{\Gamma E_{i0}}{\eta_1}\cos(\omega t + \beta_1 \zeta)\,(\mathbf{a}_\zeta \times \mathbf{a}_E)$$


* **Campo Total en Medio 1:**

$$\mathbf{E}_1 = \mathbf{E}_i + \mathbf{E}_r, \qquad \mathbf{H}_1 = \mathbf{H}_i + \mathbf{H}_r$$


* **Transmitido (Medio 2, viaja en $+\mathbf{a}_\zeta$):**

$$\mathbf{E}_t = \tau E_{i0}\cos(\omega t - \beta_2 \zeta)\,\mathbf{a}_E, \qquad \mathbf{H}_t = \frac{\tau E_{i0}}{\eta_2}\cos(\omega t - \beta_2 \zeta)\,(\mathbf{a}_\zeta \times \mathbf{a}_E)$$




* **Densidad de potencia promedio transmitida al Medio 2:**

$$\mathcal{P}_{t,\text{prom}} = \frac{\vert{}\tau E_{i0}\vert{}^2}{2\eta_2}\,\mathbf{a}_\zeta = \left(1 - \vert{}\Gamma\vert{}^2\right)\mathcal{P}_{i,\text{prom}}$$