# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

# Source files.
SRC = tree.cpp evolver.cpp config.cpp fitness.cpp generation.cpp
OBJ_DIR = ../obj
OBJ = $(OBJ_DIR)/tree.o $(OBJ_DIR)/evolver.o $(OBJ_DIR)/config.o \
			$(OBJ_DIR)/fitness.o $(OBJ_DIR)/generation.o

# Rule to build object files.
$(OBJ_DIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean

# Clean up the object files.
clean:
	rm -f $(OBJ_DIR)/*.o
