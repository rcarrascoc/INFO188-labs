NVCC = nvcc
NVCCFLAGS = -O2

TARGET = saxpy_cuda
SRC = saxpy_cuda.cu

all: $(TARGET)

$(TARGET): $(SRC)
	$(NVCC) $(NVCCFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean