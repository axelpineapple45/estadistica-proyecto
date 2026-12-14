#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <string>
#include <fstream>
#include <cstdlib>

using namespace std;

// 1. Media aritmetica
double calcular_media(const vector<double>& datos) {
    double suma = 0.0;
    for (double val : datos) {
        suma += val;
    }
    return suma / static_cast<double>(datos.size());
}

// 2. Mediana
double calcular_mediana(vector<double> datos) {
    sort(datos.begin(), datos.end());
    size_t n = datos.size();
    if (n % 2 == 0) {
        return (datos[n / 2 - 1] + datos[n / 2]) / 2.0;
    } else {
        return datos[n / 2];
    }
}

// 3. Moda (unimodal, multimodal y amodal)
void calcular_moda(vector<double> datos) {
    sort(datos.begin(), datos.end());
    size_t n = datos.size();
    int max_frec = 1, frec_actual = 1;

    for (size_t i = 1; i < n; i++) {
        if (fabs(datos[i] - datos[i - 1]) < 1e-6) {
            frec_actual++;
        } else {
            if (frec_actual > max_frec) max_frec = frec_actual;
            frec_actual = 1;
        }
    }
    if (frec_actual > max_frec) max_frec = frec_actual;

    if (max_frec == 1) {
        cout << "Moda: Amodal (todos los valores tienen frecuencia 1)\n";
        return;
    }

    cout << "Moda (Frecuencia = " << max_frec << "): ";
    frec_actual = 1;
    for (size_t i = 1; i < n; i++) {
        if (fabs(datos[i] - datos[i - 1]) < 1e-6) {
            frec_actual++;
        } else {
            if (frec_actual == max_frec) {
                cout << fixed << setprecision(2) << datos[i - 1] << " ";
            }
            frec_actual = 1;
        }
    }
    if (frec_actual == max_frec) {
        cout << fixed << setprecision(2) << datos[n - 1] << " ";
    }
    cout << "\n";
}

// 4. Percentiles, Cuartiles y Deciles (Interpolacion lineal)
double calcular_percentil(vector<double> datos, double p) {
    sort(datos.begin(), datos.end());
    size_t n = datos.size();
    double pos = (p / 100.0) * (n - 1);
    size_t idx = static_cast<size_t>(pos);
    double frac = pos - idx;

    if (idx + 1 < n) {
        return datos[idx] + frac * (datos[idx + 1] - datos[idx]);
    } else {
        return datos[idx];
    }
}

// 5. Varianza Muestral (s^2) o Poblacional (sigma^2)
double calcular_varianza(const vector<double>& datos, bool es_muestral = true) {
    double media = calcular_media(datos);
    double suma_cuadrados = 0.0;
    for (double val : datos) {
        suma_cuadrados += pow(val - media, 2);
    }
    size_t denom = es_muestral ? (datos.size() - 1) : datos.size();
    return suma_cuadrados / static_cast<double>(denom);
}

// 6. Desviacion Estandar (s o sigma)
double calcular_desviacion_estandar(const vector<double>& datos, bool es_muestral = true) {
    return sqrt(calcular_varianza(datos, es_muestral));
}

// 7. Covarianza Muestral entre X y Y
double calcular_covarianza(const vector<double>& x, const vector<double>& y) {
    double media_x = calcular_media(x);
    double media_y = calcular_media(y);
    double suma = 0.0;
    for (size_t i = 0; i < x.size(); i++) {
        suma += (x[i] - media_x) * (y[i] - media_y);
    }
    return suma / static_cast<double>(x.size() - 1);
}

// 8. Coeficiente de Correlacion de Pearson (r)
double calcular_correlacion(const vector<double>& x, const vector<double>& y) {
    double cov = calcular_covarianza(x, y);
    double sx = calcular_desviacion_estandar(x, true);
    double sy = calcular_desviacion_estandar(y, true);
    return cov / (sx * sy);
}

// 9. Matriz de Correlacion (R)
void matriz_correlacion(const vector<vector<double>>& vars, const vector<string>& nombres) {
    size_t num_vars = vars.size();
    cout << "\n--- MATRIZ DE CORRELACION (" << num_vars << "x" << num_vars << ") ---\n";
    cout << setw(8) << "";
    for (const auto& nom : nombres) {
        cout << setw(10) << nom;
    }
    cout << "\n";

    for (size_t i = 0; i < num_vars; i++) {
        cout << setw(8) << nombres[i];
        for (size_t j = 0; j < num_vars; j++) {
            double r = calcular_correlacion(vars[i], vars[j]);
            cout << setw(10) << fixed << setprecision(4) << r;
        }
        cout << "\n";
    }
}

// 10. Ajuste de Curvas por Minimos Cuadrados (y = a + bx)
void regresion_lineal(const vector<double>& x, const vector<double>& y, double& a, double& b) {
    size_t n = x.size();
    double sum_x = 0.0, sum_y = 0.0, sum_xy = 0.0, sum_x2 = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum_x += x[i];
        sum_y += y[i];
        sum_xy += x[i] * y[i];
        sum_x2 += x[i] * x[i];
    }
    b = (n * sum_xy - sum_x * sum_y) / (n * sum_x2 - sum_x * sum_x);
    a = (sum_y - b * sum_x) / static_cast<double>(n);

    cout << "\n--- AJUSTE DE CURVAS (MINIMOS CUADRADOS) ---\n";
    cout << fixed << setprecision(4)
         << "Ecuacion de la recta ajustada: y = " << a << " + " << b << "x\n";
}

// 11. Exportar datos y parametros para el modulo de visualizacion en Python
void exportar_csv(const vector<double>& x, const vector<double>& y, const vector<double>& z,
                  double a, double b, double r) {
    ofstream archivo("datos_estadistica.csv");
    if (!archivo.is_open()) {
        cerr << "Error al crear datos_estadistica.csv\n";
        return;
    }
    archivo << "# a=" << a << ",b=" << b << ",r=" << r << "\n";
    archivo << "X,Y,Z\n";
    for (size_t i = 0; i < x.size(); i++) {
        archivo << x[i] << "," << y[i] << "," << z[i] << "\n";
    }
    archivo.close();
}

int main() {
    vector<double> X = {2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0, 5.0, 5.5, 6.0,
                        6.5, 7.0, 7.0, 7.5, 8.0, 8.5, 9.0, 9.0, 9.5, 10.0};
    vector<double> Y = {52.0, 55.0, 58.0, 60.0, 63.0, 65.0, 68.0, 70.0, 72.0, 75.0,
                        78.0, 80.0, 82.0, 84.0, 86.0, 89.0, 91.0, 93.0, 95.0, 98.0};
    vector<double> Z = {8.0, 7.5, 8.0, 7.0, 7.5, 7.0, 6.5, 7.0, 6.5, 6.0,
                        6.5, 6.0, 5.5, 6.0, 5.5, 5.0, 5.5, 5.0, 4.5, 5.0};

    cout << "====================================================\n";
    cout << "   ECUACIONES DE ESTADISTICA DESCRIPTIVA EN C++\n";
    cout << "====================================================\n\n";

    cout << fixed << setprecision(4);
    cout << "--- MEDIDAS UNIVARIADAS (VARIABLE X) ---\n";
    cout << "Media: " << calcular_media(X) << "\n";
    cout << "Mediana: " << calcular_mediana(X) << "\n";
    calcular_moda(X);
    cout << "Varianza Muestral (s^2): " << calcular_varianza(X, true) << "\n";
    cout << "Desviacion Estandar Muestral (s): " << calcular_desviacion_estandar(X, true) << "\n";

    cout << fixed << setprecision(2);
    cout << "\n--- CUARTILES Y DECILES (VARIABLE X) ---\n";
    cout << "Q1 (P25): " << calcular_percentil(X, 25)
         << " | Q2 (P50): " << calcular_percentil(X, 50)
         << " | Q3 (P75): " << calcular_percentil(X, 75) << "\n";
    cout << "D1 (P10): " << calcular_percentil(X, 10)
         << " | D5 (P50): " << calcular_percentil(X, 50)
         << " | D9 (P90): " << calcular_percentil(X, 90) << "\n";

    cout << fixed << setprecision(4);
    cout << "\n--- ANALISIS BIVARIADO (X vs Y) ---\n";
    cout << "Covarianza Muestral: " << calcular_covarianza(X, Y) << "\n";
    double r_xy = calcular_correlacion(X, Y);
    cout << "Coeficiente de Correlacion de Pearson (r): " << r_xy << "\n";

    vector<vector<double>> variables = {X, Y, Z};
    vector<string> nombres = {"VarX", "VarY", "VarZ"};
    matriz_correlacion(variables, nombres);

    double a = 0.0, b = 0.0;
    regresion_lineal(X, Y, a, b);

    // Exportar datos y llamar automaticamente al script de Python (ejecucion anidada)
    exportar_csv(X, Y, Z, a, b, r_xy);
    cout << "\nEjecutando modulo de visualizacion y clusters en Python...\n";
    int status = system("python analisis_visual.py");
    if (status != 0) {
        system("python3 analisis_visual.py");
    }

    return 0;
}
