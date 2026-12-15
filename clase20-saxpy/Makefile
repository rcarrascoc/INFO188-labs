CXX = g++
CXXFLAGS = -O2 -Wall -Wextra -fopenmp

TARGET = saxpy
SRC = saxpy.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)