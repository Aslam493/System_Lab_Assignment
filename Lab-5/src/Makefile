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
	@echo "=== Running Test 1 ==="
	./$(TARGET) exec tests/Reachable.asm
	@echo ""
	@echo "=== Running Test 2 ==="
	./$(TARGET) exec tests/Unreachable.asm
	@echo ""
	@echo "=== Running Test 3 ==="
	./$(TARGET) exec tests/Transitive.asm
	@echo ""
	@echo "=== Running Test 4 ==="
	./$(TARGET) exec tests/Closure.asm
	@echo ""
	@echo "=== Running Test 5 ==="
	./$(TARGET) exec tests/Stress.asm
	@echo ""
	@echo "=== Running Test 6 ==="
	./$(TARGET) exec tests/Cyclic.asm
	@echo ""
	@echo "=== Running Test 7 ==="
	./$(TARGET) exec tests/Deep_object.asm

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET) tests/*.bc

# Clean everything including bytecode files
distclean: clean
	rm -f *.bc

.PHONY: all test clean distclean