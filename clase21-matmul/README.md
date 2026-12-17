# Producto de Matrices clásico (`matmul_cuda.cu`)
Calcula $C = A 	imes B$ para matrices $n 	imes n$ con `kernel_matmul(int n, float *a, float *b, float *c)` usando grilla y bloques 2D (`tx`, `ty`), guarda de bordes `ty < n && tx < n`, tamaño `n` por argumento y medición de tiempo con `cudaEvent_t`.

```bash
nvcc -O2 matmul_cuda.cu -o matmul_cuda
./matmul_cuda 256
./matmul_cuda 512
```