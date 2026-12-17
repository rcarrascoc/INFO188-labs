NVCC = nvcc
NVCCFLAGS = -O2

TARGET = matmul_cuda
SRC = matmul_cuda.cu

all: $(TARGET)

$(TARGET): $(SRC)
	$(NVCC) $(NVCCFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean