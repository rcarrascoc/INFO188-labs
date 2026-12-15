# INFO-188 — Laboratorios de Programación Paralela en CPU (OpenMP)

Repositorio con el código base y ejercicios prácticos de las clases de programación paralela con memoria compartida en C++ y OpenMP.

## Requisitos
- Compilador `g++` con soporte OpenMP (`-fopenmp`) y `make`.
  - **Linux (Ubuntu/Debian):** `sudo apt install build-essential`
  - **macOS (Homebrew):** `brew install gcc libomp`

---

## Clase 19: Métricas de Rendimiento, Overhead y Efecto de Memoria
Ubicación: `clase19-benchmark/`

Objetivo: medir en vivo el tiempo de ejecución ($T_p$), calcular **Speedup** ($S_p = T_1 / T_p$) y **Eficiencia** ($E_p = S_p / p$), y observar el costo de creación de hilos (*overhead*) en problemas pequeños.

### Compilación y ejecución
```bash
cd clase19-benchmark
make
./bench_omp 50000000 1
./bench_omp 50000000 2
./bench_omp 50000000 4
./bench_omp 50000000 8