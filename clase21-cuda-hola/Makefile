NVCC = nvcc
NVCCFLAGS = -O2

TARGET = hola_gpu
SRC = hola_gpu.cu

all: $(TARGET)

$(TARGET): $(SRC)
	$(NVCC) $(NVCCFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)
