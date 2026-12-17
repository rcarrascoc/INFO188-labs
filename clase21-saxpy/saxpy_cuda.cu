#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cuda_runtime.h>

__global__ void saxpy_kernel(int n, float a, const float *d_x, const float *d_y, float *d_s) {
    // blockIdx: índice del bloque dentro de la grilla (x, y, z)
    // blockDim: cantidad de hilos por bloque (x, y, z)
    // threadIdx: índice del hilo dentro de su bloque (x, y, z)
    // TODO 1: calcular el índice global del hilo en 1D
    int tid = 0;

    tid = threadIdx.x + blockIdx.x *blockDim.x;

    // TODO 2: si tid < n, calcular 
    if (tid < n)
        d_s[tid] = a * d_x[tid] + d_y[tid];
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? std::atoi(argv[1]) : 1000000;
    if (n <= 0) {
        std::fprintf(stderr, "Uso: %s [n]\n", argv[0]);
        return 1;
    }

    const float a = 3.0f;

    float *h_x = new float[n];
    float *h_y = new float[n];
    float *h_s = new float[n];

    for (int i = 0; i < n; ++i) {
        h_x[i] = 1.0f;
        h_y[i] = 2.0f;
        h_s[i] = 0.0f;
    }

    float *d_x = nullptr, *d_y = nullptr, *d_s = nullptr;

    // cudaMalloc(&puntero_device, bytes): reserva memoria en la VRAM de la GPU
    // TODO 3: reservar memoria en Device para d_x, d_y y d_s
    // ...
    cudaMalloc(&d_x, sizeof(float)*n);
    cudaMalloc(&d_y, sizeof(float)*n);

    // cudaMemcpy(destino, origen, bytes, direccion): copia datos entre Host y Device
    // Direcciones comunes: cudaMemcpyHostToDevice o cudaMemcpyDeviceToHost
    // TODO 4: copiar h_x y h_y desde Host hacia d_x y d_y
    // ...
    cudaMemcpy(d_x, h_x, sieze(float)*n, cudaMemcpyHostToDevice);
    cudaMemcpy(d_y, h_y, sieze(float)*n, cudaMemcpyHostToDevice);

    // TODO 5: definir el tamaño de bloque (block) y la grilla (grid) 1D
    const int bs = 256; // BLOCKSIZE
    dim3 block(bs, 1, 1);
    dim3 grid((n + bs - 1)/bs, 1, 1);

    cudaEvent_t start, stop;
    cudaEventCreate(&start);
    cudaEventCreate(&stop);

    // Mide el tiempo de cómputo del kernel en la GPU entre los eventos start y stop
    // TODO 6: registrar start, lanzar saxpy_kernel<<<grid, block>>>, registrar y esperar stop
    cudaEventRecord(start);
    saxpy_kernel<<<grid, block>>>(n, a, d_x, d_y, d_s);
    // cudaDeviceSynchronize(); // espera a que la GPU termine el kernel antes de continuar en CPU
    cudaEventRecord(stop);
    cudaEventSynchronize(stop);

    float ms = 0.0f;
    cudaEventElapsedTime(&ms, start, stop);

    // TODO 7: copiar d_s desde Device hacia h_s
    // ...

    int errores = 0;
    for (int i = 0; i < n; ++i) {
        if (std::fabs(h_s[i] - 5.0f) > 1e-5f) errores++;
    }
    std::printf("SAXPY n=%d (grid=%u, block=%u) | tiempo=%.6f s (%.3f ms) | errores=%d\n",
                n, grid.x, block.x, ms / 1000.0f, ms, errores);

    cudaEventDestroy(start);
    cudaEventDestroy(stop);
    cudaFree(d_x);
    cudaFree(d_y);
    cudaFree(d_s);
    delete[] h_x;
    delete[] h_y;
    delete[] h_s;
    return 0;
}