
CXX = g++
CXXFLAGS = -std=c++17 -Wall -pthread

TARGET = simulator

SOURCES = main.cpp cpu.cpp disk.cpp combined.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
