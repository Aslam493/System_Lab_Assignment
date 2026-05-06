CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

INCLUDES = \
-I./lab-3_5 \
-I./lab-3_5/ast \
-I./lab-3_5/lower \
-I./lab-3_5/vm \
-I./lab-3_5/assembler

SRC = \
Lab1/main.cpp \
lab-3_5/runner.cpp \
lab-3_5/parser.cpp \
lab-3_5/lex.yy.c \
lab-3_5/ast/ast.cpp \
lab-3_5/lower/lower.cpp \
lab-3_5/vm/vm.cpp \
lab-3_5/assembler/assembler.cpp

OBJ = $(SRC:.cpp=.o)
OBJ := $(OBJ:.c=.o)

TARGET = lab6

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

%.o: %.c
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
