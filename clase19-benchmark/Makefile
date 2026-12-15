CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -fopenmp

TARGET = bench_omp
SRC = bench_omp.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)