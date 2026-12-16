#include <iostream>
#include <cuda_runtime.h>

// Kernel: función marcada con __global__ que se ejecuta en la GPU (device)
__global__ void hola_desde_gpu() {
    // Identificador global único del hilo en una grilla 1D
    int global_tid = blockIdx.x * blockDim.x + threadIdx.x;

    printf("Hola desde GPU | bloque=%d, hilo=%d, id_global=%d\n",
           blockIdx.x, threadIdx.x, global_tid);
}

int main() {
    int num_bloques = 2;
    int hilos_por_bloque = 4;

    // Lanzamiento del kernel: <<<bloques, hilos_por_bloque>>>
    hola_desde_gpu<<<num_bloques, hilos_por_bloque>>>();

    // Verificar si ocurrió un error al lanzar el kernel
    cudaError_t err = cudaGetLastError();
    if (err != cudaSuccess) {
        std::cerr << "Error al lanzar kernel: " << cudaGetErrorString(err) << "\n";
        return 1;
    }

    // Esperar a que la GPU termine y vaciar el buffer de printf
    err = cudaDeviceSynchronize();
    if (err != cudaSuccess) {
        std::cerr << "Error en cudaDeviceSynchronize: " << cudaGetErrorString(err) << "\n";
        return 1;
    }

    std::cout << "Listo desde CPU (host).\n";
    return 0;
}
