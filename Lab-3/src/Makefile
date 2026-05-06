# Compiler
CXX = g++
CXXFLAGS = -std=c++17 -Wall -I src


# Directories
SRC_DIR = src

# Files
PARSER = $(SRC_DIR)/parser.y
LEXER  = $(SRC_DIR)/lexer.l
EXEC   = compiler

SRC = $(SRC_DIR)/main.cpp \
      $(SRC_DIR)/ast.cpp \
      $(SRC_DIR)/symbol.cpp \
      $(SRC_DIR)/evaluation.cpp

# Default target
all: $(EXEC)

# Bison
parser.tab.c parser.tab.h: $(PARSER)
	bison -d $(PARSER)

# Flex
lex.yy.c: $(LEXER) parser.tab.h
	flex $(LEXER)

# Build executable
$(EXEC): parser.tab.c lex.yy.c $(SRC)
	$(CXX) $(CXXFLAGS) parser.tab.c lex.yy.c $(SRC) -o $(EXEC)

# Run program
run: $(EXEC)
	./$(EXEC) < test.txt

# Clean
clean:
	rm -f parser.tab.c parser.tab.h lex.yy.c $(EXEC)
