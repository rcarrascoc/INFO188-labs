# SAXPY en GPU (`saxpy_cuda.cu`)
Calcula $s[i] = a \cdot x[i] + y[i]$ para un vector de tamaño `n` (pasado como argumento o por defecto), cubriendo:
- Reserva en VRAM (`cudaMalloc`) y copias `Host <-> Device` (`cudaMemcpyHostToDevice` / `cudaMemcpyDeviceToHost`).
- Configuración de `dim3 block` y `dim3 grid` en 1D, índice `tid` y guarda `tid < n`.
- Medición de tiempo de cómputo en GPU con `cudaEvent_t` y `cudaEventElapsedTime` (y `cudaDeviceSynchronize()`).
- Liberación de memoria con `cudaFree`.

```bash
nvcc -O2 saxpy_cuda.cu -o saxpy_cuda
./saxpy_cuda 1000000
```

