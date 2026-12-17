#include <cmath>
#include <cstdlib>
#include <iostream>
#include <omp.h>
#include <vector>

// ============================================================================
// TODO: Implementar SAXPY en paralelo con OpenMP
// Operación: s[i] = a * x[i] + y[i]  para todo i en [0, n)
// ============================================================================
void saxpy_omp(long n, float a, const float *x, const float *y, float *s) {
    // TODO: agregar directiva #pragma omp parallel for y el bucle sobre i
    #pragma omp parallel for
    for (int i = 0; i < n; ++i)
        s[i] = a * x[i] + y[i];
}

// Verificación automática: si x[i] = 1.0f, y[i] = 2.0f y a = 3.0f,
// entonces cada elemento de s debe valer 3.0f * 1.0f + 2.0f = 5.0f
bool verificar(long n, const float *s, float esperado, float tol = 1e-4f) {
    for (long i = 0; i < n; ++i) {
        if (std::fabs(s[i] - esperado) > tol) {
            std::cerr << "[ERROR] Índice " << i << ": obtenido " << s[i]
                      << ", esperado " << esperado << "\n";
            return false;
        }
    }
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Uso: " << argv[0] << " <n> <nt>\n";
        return 1;
    }

    long n = std::atol(argv[1]);
    int nt = std::atoi(argv[2]);
    if (n <= 0 || nt <= 0) {
        std::cerr << "Error: n y nt deben ser enteros positivos.\n";
        return 1;
    }

    omp_set_num_threads(nt);

    const float a = 3.0f;
    std::vector<float> x(n, 1.0f);
    std::vector<float> y(n, 2.0f);
    std::vector<float> s(n, 0.0f);

    double t0 = omp_get_wtime();
    saxpy_omp(n, a, x.data(), y.data(), s.data());
    double t1 = omp_get_wtime();

    double tiempo = t1 - t0;
    // Tráfico de memoria: leer x (4B) + leer y (4B) + escribir s (4B) = 12 bytes por elemento
    double gb_s = (12.0 * static_cast<double>(n)) / (tiempo * 1e9);
    bool ok = verificar(n, s.data(), 5.0f);

    std::cout << "SAXPY | n=" << n
              << " | nt=" << nt
              << " | Tiempo=" << tiempo << " s"
              << " | Ancho de banda=" << gb_s << " GB/s"
              << " | s[0]=" << s[0]
              << " | Verificación=" << (ok ? "OK" : "FALLÓ") << "\n";

    return ok ? 0 : 1;
}