# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g

# Source files.
SRC = graphics.cpp
OBJ_DIR = ../obj
OBJ = $(OBJ_DIR)/grapics.o

# Rule to build object files.
$(OBJ_DIR)/%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean

# Clean up the object files.
clean:
	rm -f $(OBJ_DIR)/*.o
