#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <omp.h>

// Inicializa una matriz n x n con un valor constante (índice 1D: fila * n + col)
void init_matrix(double *M, int n, double val) {
    for (int i = 0; i < n * n; ++i) {
        M[i] = val;
    }
}

// ============================================================================
// 1. Versión secuencial de referencia: C = A * B (matrices n x n en 1D)
// ============================================================================
void sequential_matmul(const double *A, const double *B, double *C, int n) {
    init_matrix(C, n, 0.0);

    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double a_ik = A[i * n + k];
            for (int j = 0; j < n; ++j) {
                C[i * n + j] += a_ik * B[k * n + j];
            }
        }
    }
}

// ============================================================================
// 2. Versión paralela manual por bloques (Tiling 2D) con OpenMP básico
// ============================================================================
void parallel_matmul(const double *A, const double *B, double *C, int n, int bs) {
    init_matrix(C, n, 0.0);

    // TODO (Tip): Paraleliza los bucles de bloques (ii, jj) con '#pragma omp parallel for collapse(2)'.
    // Pista: avanza en pasos de 'bs' (ii, jj, kk), acota el borde con std::min(..., n) y recorre i -> k -> j dentro del mosaico.

    //int i_end = std::min(ii + bs, n);
    //int j_end = std::min(jj + bs, n);
    //int k_end = std::min(kk + bs, n);
}

// ============================================================================
// 3. Versión paralela elegante con OpenMP (reparto por filas con num_threads)
// ============================================================================
void omp_matmul(const double *A, const double *B, double *C, int n, int nt) {
    init_matrix(C, n, 0.0);

    // TODO (Tip): Agrega '#pragma omp parallel for num_threads(nt)' justo antes del bucle i.
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            double a_ik = A[i * n + k];
            for (int j = 0; j < n; ++j) {
                C[i * n + j] += a_ik * B[k * n + j];
            }
        }
    }
}

bool verificar(const double *C, int n, double esperado, double tol = 1e-3) {
    for (int i = 0; i < n * n; ++i) {
        if (std::fabs(C[i] - esperado) > tol) {
            std::cerr << "[ERROR] Índice " << i << ": obtenido " << C[i]
                      << ", esperado " << esperado << "\n";
            return false;
        }
    }
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        std::cerr << "Uso: " << argv[0] << " <n> <nt> <seq|manual|omp> <bs>\n";
        return 1;
    }

    int n = std::atoi(argv[1]);
    int nt = std::atoi(argv[2]);
    std::string modo = argv[3];
    int bs = std::atoi(argv[4]);

    if (n <= 0 || nt <= 0 || bs <= 0) {
        std::cerr << "Error: n, nt y bs deben ser enteros positivos.\n";
        return 1;
    }

    omp_set_num_threads(nt);

    double *A = new double[n * n];
    double *B = new double[n * n];
    double *C = new double[n * n];

    // Prueba: A = 1.0, B = 2.0 -> cada celda de C debe valer 2.0 * n
    init_matrix(A, n, 1.0);
    init_matrix(B, n, 2.0);

    double t0 = omp_get_wtime();

    if (modo == "seq") {
        sequential_matmul(A, B, C, n);
    } else if (modo == "manual") {
        parallel_matmul(A, B, C, n, bs);
    } else if (modo == "omp") {
        omp_matmul(A, B, C, n, nt);
    } else {
        std::cerr << "Modo inválido: '" << modo << "'. Usa 'seq', 'manual' o 'omp'.\n";
        delete[] A;
        delete[] B;
        delete[] C;
        return 1;
    }

    double t1 = omp_get_wtime();

    double total = 2.0 * static_cast<double>(n);
    bool ok = verificar(C, n, total);

    std::cout << "Modo: " << modo
              << " | n=" << n
              << " | nt=" << nt
              << " | bs=" << bs
              << " | Tiempo=" << (t1 - t0) << " s"
              << " | C[0]=" << C[0]
              << " | Verificación=" << (ok ? "OK" : "FALLÓ") << "\n";

    delete[] A;
    delete[] B;
    delete[] C;
    return ok ? 0 : 1;
}