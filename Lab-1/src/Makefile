# Makefile for Mini UNIX Shell

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGET = myshell
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
