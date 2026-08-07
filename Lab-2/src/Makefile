# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -g

# Default target
all: main test

# Debugger program
main: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

# Sample target for the debugger (non-PIE enables stable addresses)
test: Tests/test1.cpp
	$(CXX) $(CXXFLAGS) -no-pie Tests/test1.cpp -o test

# Clean
.PHONY: clean
clean:
	rm -f main test *.o
