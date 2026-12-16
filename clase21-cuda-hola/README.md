# Clase 21 — Introducción a GPU con CUDA: Instalación y Primer Programa

En esta guía aprenderás a verificar/instalar el driver de NVIDIA y el compilador `nvcc` (CUDA Toolkit) en **Linux**, **Windows (WSL2)** y **macOS**, y a compilar y ejecutar tu primer programa paralelo en GPU (**Hola Mundo**).

---

## 1. Requisitos previos
- Para ejecutar CUDA de forma **local** se requiere una **GPU NVIDIA** compatible con CUDA.
- **Nota importante para macOS:** Las Mac modernas (Apple Silicon M1/M2/M3/M4 y equipos Intel recientes) **no tienen soporte nativo para CUDA ni `nvcc`**. En macOS debes trabajar conectándote por **SSH** a un laboratorio/servidor Linux con GPU NVIDIA o usar **Google Colab** (con entorno de ejecución GPU T4).

---

## 2. Verificar si ya tienes Driver y CUDA instalados (Linux / WSL2)
Antes de instalar nada, abre tu terminal y ejecuta:

```bash
nvidia-smi
nvcc --version
```

- Si `nvidia-smi` muestra tu GPU, el driver ya está instalado.
- Si `nvcc --version` muestra una versión (ej. `release 12.x` o `13.x`), ya tienes el CUDA Toolkit listo y puedes saltar directamente al **Paso 4**.

---

## 3. Instalación paso a paso según tu sistema operativo

### Opción A — Linux (Ubuntu 22.04 / 24.04)

#### 1) Instalar el driver de NVIDIA
```bash
sudo ubuntu-drivers install
sudo reboot
```
> *Verificación:* Tras reiniciar, ejecuta `nvidia-smi`. Debe aparecer el modelo de tu GPU y la versión del driver.

#### 2) Agregar el repositorio oficial de CUDA (ejemplo Ubuntu 24.04)
```bash
wget https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2404/x86_64/cuda-keyring_1.1-1_all.deb
sudo dpkg -i cuda-keyring_1.1-1_all.deb
sudo apt update
```
*(Si usas Ubuntu 22.04, reemplaza `ubuntu2404` por `ubuntu2204` en la URL).*

#### 3) Instalar CUDA Toolkit (`nvcc`) y configurar el `PATH`
```bash
sudo apt install -y cuda-toolkit
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
source ~/.bashrc
```
> *Verificación:* Ejecuta `nvcc --version`.

---

### Opción B — Windows con WSL2 (Ubuntu)

> **Nota importante:** El driver de NVIDIA se instala **SOLO en Windows**, **NUNCA dentro de Ubuntu/WSL2**.

#### 1) Instalar el driver NVIDIA en Windows
Descarga e instala el driver oficial de NVIDIA para Windows (GeForce / RTX).

#### 2) Verificar desde la terminal de WSL2 (Ubuntu)
```bash
nvidia-smi
```
Si muestra tu GPU, WSL2 ya está conectado al driver de Windows.

#### 3) Instalar el CUDA Toolkit específico para WSL (`wsl-ubuntu`)
```bash
wget https://developer.download.nvidia.com/compute/cuda/repos/wsl-ubuntu/x86_64/cuda-keyring_1.1-1_all.deb
sudo dpkg -i cuda-keyring_1.1-1_all.deb
sudo apt update
sudo apt install -y cuda-toolkit
```

#### 4) Configurar el `PATH` en WSL2
```bash
echo 'export PATH=/usr/local/cuda/bin:$PATH' >> ~/.bashrc
source ~/.bashrc
nvcc --version
```

---

### Opción C — macOS (Alternativas con GPU NVIDIA)

Como macOS no soporta CUDA nativamente, tienes esta opción rápidas para la clase:


#### Alternativa: Usar Google Colab (sin instalar nada)
1. Crea un notebook en [Google Colab](https://colab.research.google.com/).
2. Ve a **Entorno de ejecución → Cambiar tipo de entorno de ejecución → GPU (T4)**.
3. Verifica y compila en celdas del notebook:
   ```bash
   !nvidia-smi
   !nvcc --version
   ```
   Puedes subir `hola_gpu.cu` o escribirlo con `%%writefile hola_gpu.cu` y ejecutar `!nvcc -O2 hola_gpu.cu -o hola_gpu && ./hola_gpu`.

---

## 4. Compilar y ejecutar tu primer programa en GPU (`hola_gpu.cu`)

Este ejemplo lanza **2 bloques × 4 hilos = 8 hilos en total** en la GPU, y cada hilo imprime su identificador de bloque, hilo local e índice global.

```bash
make
./hola_gpu
```

*(También puedes compilarlo manualmente con: `nvcc -O2 hola_gpu.cu -o hola_gpu`)*

### Salida esperada (ejemplo)
```text
Hola desde GPU | bloque=0, hilo=0, id_global=0
Hola desde GPU | bloque=0, hilo=1, id_global=1
...
Listo desde CPU (host).
```
> **Nota importante:** Como los bloques se ejecutan en paralelo sin una barrera global entre ellos, el orden en que aparecen las líneas de distintos bloques puede variar entre ejecuciones.

---

## 5. Problemas comunes
- **`nvcc: command not found`:** El binario no está en tu `PATH`. Ejecuta:
  ```bash
  export PATH=/usr/local/cuda/bin:$PATH
  ```
- **`nvidia-smi` no responde o falla tras reiniciar (Linux):** Si tu equipo tiene *Secure Boot* activado, el sistema puede requerir inscribir la clave MOK en el arranque o desactivar *Secure Boot* en BIOS.
- **WSL2 se rompe tras instalar `cuda` completo:** Usa siempre el repositorio `wsl-ubuntu` y el paquete `cuda-toolkit` (no `cuda` a secas, porque intenta instalar el driver de Linux encima del de Windows).
