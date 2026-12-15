#include <cmath>
#include <cstdlib>
#include <iostream>
#include <omp.h>
#include <vector>

int main(int argc, char *argv[]) {
    if (argc < 3) {
        std::cerr << "Uso: " << argv[0] << " <n> <num_threads>\n";
        return 1;
    }

    long n = std::atol(argv[1]);
    int p = std::atoi(argv[2]);
    if (n <= 0 || p <= 0) {
        std::cerr << "Error: n y num_threads deben ser enteros positivos.\n";
        return 1;
    }

    omp_set_num_threads(p);

    std::vector<double> A(n, 1.5), B(n, 2.5), C(n, 0.0);

    double t0 = omp_get_wtime();
    #pragma omp parallel for
    for (long i = 0; i < n; ++i) {
        C[i] = std::sin(A[i]) * std::cos(B[i]) + std::sqrt(A[i] + B[i]);
    }
    double t1 = omp_get_wtime();

    std::cout << "n=" << n
              << " | p=" << p
              << " | Tiempo=" << (t1 - t0) << " s"
              << " | C[0]=" << C[0] << "\n";
    return 0;
}