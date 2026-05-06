# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -g

# Default target
all: main test

# Debugger program
main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

# Test program (NON-PIE is IMPORTANT)
test: test.cpp
	$(CXX) $(CXXFLAGS) -no-pie test.cpp -o test

# Clean
.PHONY: clean
clean:
	rm -f main test *.o
