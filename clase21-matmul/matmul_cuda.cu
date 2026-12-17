#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cuda_runtime.h>

constexpr int BSIZE2D = 16;

__global__ void kernel_matmul(int n, float *a, float *b, float *c) {
    // blockIdx.x / blockIdx.y: posición del bloque en la grilla 2D
    // blockDim.x / blockDim.y: hilos por bloque en cada eje
    // threadIdx.x / threadIdx.y: posición del hilo dentro de su bloque
    // TODO 1: calcular tx (columna, eje x) y ty (fila, eje y)
    int tx = 0;
    int ty = 0;

    // TODO 2: si ty < n && tx < n, acumular a[ty*n + k] * b[k*n + tx] y asignar c[ty*n + tx]
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? std::atoi(argv[1]) : 256;
    if (n <= 0) {
        std::fprintf(stderr, "Uso: %s [n]\n", argv[0]);
        return 1;
    }

    const size_t total = static_cast<size_t>(n) * static_cast<size_t>(n);
    const size_t bytes = total * sizeof(float);

    float *h_a = new float[total];
    float *h_b = new float[total];
    float *h_c = new float[total];

    for (size_t i = 0; i < total; ++i) {
        h_a[i] = 1.0f;
        h_b[i] = 2.0f;
        h_c[i] = 0.0f;
    }

    float *d_a = nullptr, *d_b = nullptr, *d_c = nullptr;

    // cudaMalloc(&puntero_device, bytes): reserva espacio en memoria de la GPU
    cudaMalloc(&d_a, bytes);
    cudaMalloc(&d_b, bytes);
    cudaMalloc(&d_c, bytes);

    // cudaMemcpy(destino, origen, bytes, direccion): transfiere bloques de bytes entre Host y Device
    cudaMemcpy(d_a, h_a, bytes, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, h_b, bytes, cudaMemcpyHostToDevice);

    dim3 block(BSIZE2D, BSIZE2D, 1);
    dim3 grid((n + BSIZE2D - 1) / BSIZE2D, (n + BSIZE2D - 1) / BSIZE2D, 1);

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    // Mide el tiempo de ejecución del kernel en la GPU en milisegundos (ms)
    // TODO 3: lanzar kernel_matmul y medir su tiempo
    cudaEventRecord(start);
    kernel_matmul<<<grid, block>>>(n, d_a, d_b, d_c);
    cudaDeviceSynchronize(); // bloquea el Host hasta que termine el kernel en Device
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float ms = 0.0f;
    cudaEventElapsedTime(&ms, start, stop);

    cudaMemcpy(h_c, d_c, bytes, cudaMemcpyDeviceToHost);

    float esperado = 2.0f * static_cast<float>(n);
    int errores = 0;
    for (size_t i = 0; i < total; ++i) {
        if (std::fabs(h_c[i] - esperado) > 1e-2f) errores++;
    }
    std::printf("Matmul n=%d (%.0f esperado) | tiempo=%.6f s (%.3f ms) | errores=%d\n",
                n, esperado, ms / 1000.0f, ms, errores);

    cudaEventDestroy(start);
    cudaEventDestroy(stop);
    cudaFree(d_a);
    cudaFree(d_b);
    cudaFree(d_c);
    delete[] h_a;
    delete[] h_b;
    delete[] h_c;
    return 0;
}