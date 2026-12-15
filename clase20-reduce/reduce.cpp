#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <omp.h>

// ============================================================================
// 1. Versión secuencial de referencia
// ============================================================================
double sequential_reduction(double *x, long n) {
    double total = 0.0;
    for (long i = 0; i < n; ++i) {
        total += x[i];
    }
    return total;
}

// ============================================================================
// 2. Versión paralela manual: suma por segmento + árbol con while y barrier
// ============================================================================
double parallel_reduction(double *x, long n, int nt) {
    double *results = new double[nt];
    double total = 0.0;

    #pragma omp parallel shared(results, total)
    {
        int tid = omp_get_thread_num();
        results[tid] = 0.0;

        long segment = (n + nt - 1) / nt;
        long start = segment * tid;
        long end = start + segment;

        // Variable acumuladora local de cada hilo para la Fase 1
        double lsum = 0.0;

        // FASE 1 (sub-resultados)
        // TODO (Tip): Recorre i de start a end (sin pasar de n) acumulando x[i] en lsum, y asigna lsum a results[tid].

        #pragma omp barrier

        // FASE 2 (unión de sub-resultados)
        // TODO (Tip): Divide workers entre 2 en cada vuelta y usa #pragma omp barrier al final de cada iteración.
        int workers = nt / 2;
        while (workers > 0) {
            if (tid < workers) {
                // ...
            }

            // ...
            #pragma omp barrier
        }

        if (tid == 0) {
            total = results[0];
        }
    }

    delete[] results;
    return total;
}

// ============================================================================
// 3. Versión paralela elegante: cláusula reduction de OpenMP
// ============================================================================
double omp_reduction(double *x, long n, int nt) {
    double total = 0.0;

    // TODO (Tip): Usa '#pragma omp parallel for num_threads(nt) reduction(+:total)' acumulando x[i] en total.

    return total;
}

int main(int argc, char *argv[]) {
    if (argc < 4) {
        std::cerr << "Uso: " << argv[0] << " <n> <nt> <seq|manual|omp>\n";
        return 1;
    }

    long n = std::atol(argv[1]);
    int nt = std::atoi(argv[2]);
    std::string modo = argv[3];

    if (n <= 0 || nt <= 0) {
        std::cerr << "Error: n y nt deben ser enteros positivos.\n";
        return 1;
    }

    omp_set_num_threads(nt);

    double *x = new double[n];
    for (long i = 0; i < n; ++i) {
        x[i] = 1.0;
    }

    double t0 = omp_get_wtime();
    double total = 0.0;

    if (modo == "seq") {
        total = sequential_reduction(x, n);
    } else if (modo == "manual") {
        total = parallel_reduction(x, n, nt);
    } else if (modo == "omp") {
        total = omp_reduction(x, n, nt);
    } else {
        std::cerr << "Modo inválido: '" << modo << "'. Usa 'seq', 'manual' o 'omp'.\n";
        delete[] x;
        return 1;
    }
    double t1 = omp_get_wtime();

    double esperado = static_cast<double>(n);
    bool ok = std::fabs(total - esperado) < 1e-3;

    std::cout << "Modo: " << modo
              << " | n=" << n
              << " | nt=" << nt
              << " | Tiempo=" << (t1 - t0) << " s"
              << " | Total=" << total
              << " | Verificación=" << (ok ? "OK" : "FALLÓ") << "\n";

    delete[] x;
    return ok ? 0 : 1;
}