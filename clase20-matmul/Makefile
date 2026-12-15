CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -fopenmp

TARGET = matmul
SRC = matmul.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)