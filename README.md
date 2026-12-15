# INFO-188 — Laboratorios de Programación Paralela en CPU (OpenMP)

Repositorio con el código base, plantillas de ejercicios y soluciones de referencia para las clases de programación paralela con memoria compartida en C++ y OpenMP.

## Requisitos
- Compilador `g++` con soporte OpenMP (`-fopenmp`) y `make`.
  - **Linux (Ubuntu/Debian):** `sudo apt install build-essential`
  - **macOS (Homebrew):** `brew install gcc libomp`

---

## Estructura del Repositorio

```text
info188-openmp-labs/
├── README.md
├── .gitignore
├── clase19-benchmark/    # Demo y práctica de escalamiento (Speedup y Eficiencia)
├── clase20-saxpy/        # Patrón Map 1D en paralelo (s[i] = a * x[i] + y[i])
├── clase20-reduce/       # Reducción paralela manual (árbol + barrier) vs OpenMP
├── clase20-matmul/       # Multiplicación de matrices (secuencial, bloques 2D y filas)
└── soluciones/           # Implementaciones de referencia completas
```

---

## 1. Clase 19: Métricas de Rendimiento, Overhead y Escalamiento
Ubicación: `clase19-benchmark/`

**Objetivo:** Compilar con `-fopenmp`, medir tiempos reales ($T_p$), calcular **Speedup** ($S_p = T_1 / T_p$) y **Eficiencia** ($E_p = S_p / p$), y observar el *overhead* de creación de hilos cuando `n` es pequeño.

### Compilación y ejemplos de ejecución
```bash
cd clase19-benchmark
make

# Escalamiento fuerte (n fijo = 50.000.000, variando hilos p)
./bench_omp 50000000 1
./bench_omp 50000000 2
./bench_omp 50000000 4
./bench_omp 50000000 8

# Efecto del tamaño de entrada (overhead en problema pequeño)
./bench_omp 10000 1
./bench_omp 10000 4
```

---

## 2. Clase 20 — Ejercicio 1: SAXPY (`s[i] = a * x[i] + y[i]`)
Ubicación: `clase20-saxpy/`

**Objetivo:** Completar `saxpy_omp` usando `#pragma omp parallel for` y observar el techo de ancho de banda de memoria (*memory-bound*).

### Compilación y ejemplos de ejecución
```bash
cd clase20-saxpy
make

./saxpy 100000000 1
./saxpy 100000000 2
./saxpy 100000000 4
./saxpy 100000000 8
```

---

## 3. Clase 20 — Ejercicio 2: Reducción Paralela (`seq` vs `manual` vs `omp`)
Ubicación: `clase20-reduce/`

**Objetivo:** Implementar la suma de un arreglo de tamaño `n` de dos formas paralelas y compararlas contra la versión secuencial:
1. `manual`: suma local por segmento (`lsum`) en `results[tid]`, `#pragma omp barrier` y reducción en árbol con `while` y `workers`.
2. `omp`: reducción idiomática mediante `reduction(+:total)`.

### Compilación y ejemplos de ejecución
```bash
cd clase20-reduce
make

# Comparación de tiempos y verificación (usar nt potencia de 2 en manual)
./reduce 100000000 4 seq
./reduce 100000000 4 manual
./reduce 100000000 4 omp
```

---

## 4. Clase 20 — Ejercicio 3: Multiplicación de Matrices (`seq` vs `manual` vs `omp`)
Ubicación: `clase20-matmul/`

**Objetivo:** Implementar y comparar tres estrategias para $C = A 	imes B$ de tamaño $n 	imes n$:
1. `seq`: versión secuencial con orden de bucles `i -> k -> j`.
2. `manual`: paralelización por bloques 2D (*Tiling*) de tamaño `bs x bs` con `#pragma omp parallel for collapse(2)` para aprovechar la Caché L1.
3. `omp`: reparto paralelo por filas con `#pragma omp parallel for num_threads(nt)`.

### Firma del programa
```bash
./matmul <n> <nt> <seq|manual|omp> <bs>
```

### Compilación y ejemplos de ejecución
```bash
cd clase20-matmul
make

# Prueba rápida de bordes irregulares (n no múltiplo de bs)
./matmul 100 4 manual 32

# Benchmark comparativo en matriz 1024 x 1024 con 4 hilos y bloque 32
./matmul 1024 4 seq 32
./matmul 1024 4 omp 32
./matmul 1024 4 manual 32
```

by Roberto Carrasco