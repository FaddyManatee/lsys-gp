# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g

# Source files.
SRC = graphics.cpp
OBJ_DIR = ../obj
OBJ = $(OBJ_DIR)/grapics.o
HEADERS = ../../include/graphics.h ../../include/vec3.h ../../include/tree.h

# Rule to build object files.
$(OBJ_DIR)/%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean

# Clean up the object files.
clean:
	rm -f $(OBJ_DIR)/*.o
