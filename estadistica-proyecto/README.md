# Estadística Descriptiva — Pipeline Híbrido C++ + Python

Proyecto académico de **Estadística Descriptiva** desarrollado en **C++17** y **Python 3** para calcular métricas univariadas, bivariadas y multivariadas, ajuste por mínimos cuadrados, gráfico de dispersión XY y análisis de clústeres mediante **K-Means ($K=2$)** de forma anidada y reproducible.

---

## Arquitectura del Proyecto

El flujo opera en dos etapas enlazadas automáticamente:

1. **Núcleo de cálculo en C++ (`proyecto_estadistica.cpp`)**
   - Calcula medidas univariadas sobre $X$: media aritmética ($\bar{x}$), mediana ($\tilde{x}$), moda (amodal, unimodal o multimodal), varianza muestral ($s^2$), desviación estándar muestral ($s$), cuartiles ($Q_1, Q_2, Q_3$) y deciles ($D_1, D_5, D_9$).
   - Calcula análisis bivariado entre $X$ y $Y$: covarianza muestral ($s_{xy}$), coeficiente de correlación de Pearson ($r$) y recta de regresión por mínimos cuadrados ($\hat{y} = a + bx$).
   - Construye la matriz de correlación $3 \times 3$ para las variables $X$, $Y$ y $Z$.
   - Exporta los datos y parámetros ajustados a `datos_estadistica.csv` e invoca automáticamente a Python (`system("python analisis_visual.py")`, con respaldo a `python3`).

2. **Módulo de visualización y clústeres en Python (`analisis_visual.py`)**
   - Lee `datos_estadistica.csv` generado por C++.
   - Genera `grafico_dispersion_xy.png` con las observaciones y la recta de mínimos cuadrados.
   - Aplica **K-Means ($K=2$)** sobre $(X, Y)$, muestra los centroides en consola y guarda `analisis_clusters_kmeans.png`.

---

## Estructura del Repositorio

```text
├── proyecto_estadistica.cpp   # Cálculos estadísticos en C++ + exportación + llamada anidada a Python
├── analisis_visual.py         # Gráfico de dispersión XY y análisis de clústeres (K-Means)
├── requirements.txt           # Dependencias de Python (numpy, matplotlib)
├── .gitignore                 # Exclusión de binarios, CSV generado e imágenes
└── README.md                  # Documentación del proyecto
```

---

## Requisitos

- Compilador C++ compatible con C++17 (`g++`)
- Python 3.8+ con `numpy` y `matplotlib`

Instalar dependencias de Python:

```bash
pip install -r requirements.txt
```

---

## Compilación y Ejecución

Compila el archivo en C++ y ejecuta el binario; el programa imprimirá los resultados estadísticos en consola y ejecutará automáticamente `analisis_visual.py`:

```bash
g++ -std=c++17 -O2 proyecto_estadistica.cpp -o proyecto_estadistica
./proyecto_estadistica
```

En **Windows** (PowerShell o CMD):

```powershell
g++ -std=c++17 -O2 proyecto_estadistica.cpp -o proyecto_estadistica.exe
.\proyecto_estadistica.exe
```

---

## Archivos Generados al Ejecutar

- `datos_estadistica.csv`: dataset y parámetros ($a$, $b$, $r$) exportados por C++.
- `grafico_dispersion_xy.png`: dispersión de $(X, Y)$ con recta ajustada.
- `analisis_clusters_kmeans.png`: segmentación en dos clústeres con centroides $\mu_1$ y $\mu_2$.
