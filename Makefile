CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = cache_sim
SRC = cache_sim.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)