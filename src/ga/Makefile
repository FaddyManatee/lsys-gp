# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

# Source files.
SRC = tree.cpp
OBJ_DIR = ../obj
OBJ = $(OBJ_DIR)/tree.o
HEADERS = ../../include/tree.h ../../include/symbols.h ../../include/mat33.h

# Rule to build object files.
$(OBJ_DIR)/%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean

# Clean up the object files.
clean:
	rm -f $(OBJ_DIR)/*.o
