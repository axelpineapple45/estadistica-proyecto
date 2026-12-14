import numpy as np
import matplotlib.pyplot as plt


def cargar_datos(ruta="datos_estadistica.csv"):
    with open(ruta, "r", encoding="utf-8") as f:
        header_meta = f.readline().strip()
    meta = {}
    if header_meta.startswith("#"):
        for par in header_meta[1:].split(","):
            k, v = par.split("=")
            meta[k.strip()] = float(v.strip())
    datos = np.loadtxt(ruta, delimiter=",", skiprows=2)
    return datos[:, 0], datos[:, 1], meta


def kmeans_2d(X, Y, k=2, max_iter=50):
    puntos = np.column_stack((X, Y))
    centroides = np.array([puntos[0], puntos[-1]], dtype=float)
    etiquetas = np.zeros(len(puntos), dtype=int)

    for _ in range(max_iter):
        distancias = np.linalg.norm(puntos[:, None, :] - centroides[None, :, :], axis=2)
        nuevas_etiquetas = np.argmin(distancias, axis=1)
        if np.array_equal(etiquetas, nuevas_etiquetas):
            break
        etiquetas = nuevas_etiquetas
        for j in range(k):
            if np.any(etiquetas == j):
                centroides[j] = puntos[etiquetas == j].mean(axis=0)
    return etiquetas, centroides


def graficar_dispersion(X, Y, a, b, r):
    plt.figure(figsize=(7.2, 4.5), dpi=300)
    plt.scatter(
        X, Y, color="#1E3A8A", s=65, alpha=0.88, edgecolors="white", linewidth=0.8,
        label=f"Observaciones muestrales (n={len(X)})"
    )
    x_line = np.linspace(X.min() - 0.2, X.max() + 0.2, 100)
    plt.plot(
        x_line, a + b * x_line, color="#B91C1C", linestyle="--", linewidth=2,
        label=f"Ajuste lineal: y = {a:.4f} + {b:.4f}x (r = {r:.4f})"
    )
    plt.title(
        "Gráfico de Dispersión XY: Horas de Estudio vs. Calificación Final",
        fontsize=11, fontweight="bold", color="#0F172A", pad=12
    )
    plt.xlabel("Horas semanales de estudio (X)", fontsize=10, color="#334155")
    plt.ylabel("Calificación final (Y)", fontsize=10, color="#334155")
    plt.grid(True, linestyle=":", alpha=0.6, color="#94A3B8")
    plt.legend(frameon=True, facecolor="#F8FAFC", edgecolor="#CBD5E1", fontsize=8.5)
    plt.tight_layout()
    plt.savefig("grafico_dispersion_xy.png", dpi=300)
    plt.close()


def graficar_clusters(X, Y, etiquetas, centroides):
    plt.figure(figsize=(7.2, 4.5), dpi=300)
    colores = ["#0D9488", "#2563EB"]
    nombres = ["Clúster 1: Dedicación moderada", "Clúster 2: Dedicación alta"]

    for j in range(len(centroides)):
        mask = etiquetas == j
        plt.scatter(
            X[mask], Y[mask], color=colores[j], s=70,
            label=f"{nombres[j]} (n={np.sum(mask)})"
        )

    plt.scatter(
        centroides[:, 0], centroides[:, 1], color="#DC2626", marker="X",
        s=180, edgecolors="black", linewidth=1.2, zorder=5,
        label=r"Centroides ($\mu_1, \mu_2$)"
    )

    for j, (cx, cy) in enumerate(centroides):
        offset = (10, -14) if j == 0 else (-82, 10)
        plt.annotate(
            rf"$\mu_{j+1}$ ({cx:.2f}, {cy:.2f})", (cx, cy),
            textcoords="offset points", xytext=offset,
            fontsize=9, fontweight="bold", color=colores[j]
        )

    plt.title(
        "Análisis de Clústeres mediante Algoritmo K-Means (K = 2)",
        fontsize=11, fontweight="bold", color="#0F172A", pad=12
    )
    plt.xlabel("Horas semanales de estudio (X)", fontsize=10, color="#334155")
    plt.ylabel("Calificación final (Y)", fontsize=10, color="#334155")
    plt.grid(True, linestyle=":", alpha=0.6, color="#94A3B8")
    plt.legend(frameon=True, facecolor="#F8FAFC", edgecolor="#CBD5E1", fontsize=8.5)
    plt.tight_layout()
    plt.savefig("analisis_clusters_kmeans.png", dpi=300)
    plt.close()


if __name__ == "__main__":
    X, Y, meta = cargar_datos()
    graficar_dispersion(X, Y, meta["a"], meta["b"], meta["r"])
    etiquetas, centroides = kmeans_2d(X, Y, k=2)
    graficar_clusters(X, Y, etiquetas, centroides)
    print("\n--- ANALISIS DE CLUSTERS (PYTHON K-MEANS, K=2) ---")
    for j, (cx, cy) in enumerate(centroides, start=1):
        print(f"Centroide Cluster {j}: ({cx:.2f}, {cy:.2f})")
    print("Graficas guardadas: grafico_dispersion_xy.png y analisis_clusters_kmeans.png")
