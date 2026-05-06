CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = vm.exe
SOURCES = main.cpp vm/vm.cpp assembler/assembler.cpp
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Link executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run tests
test: $(TARGET)
	@echo "=== Running Circle Test ==="
	./$(TARGET) exec tests/circle.asm
	@echo ""
	@echo "=== Running Function Call Test ==="
	./$(TARGET) exec tests/function_call.asm
	@echo ""
	@echo "=== Running Nested Calls Test ==="
	./$(TARGET) exec tests/nested_calls.asm
	@echo ""
	@echo "=== Running Sum Loop Test ==="
	./$(TARGET) exec tests/sum_loop.asm
	@echo ""
	@echo "=== Running Factorial Test ==="
	./$(TARGET) exec tests/factorial.asm

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) tests/*.bc

# Clean everything including bytecode files
distclean: clean
	rm -f *.bc

.PHONY: all test clean distclean