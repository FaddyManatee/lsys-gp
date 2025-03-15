# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

# Source files.
SRC = main.cpp
OBJ_DIR = ../obj
OBJ = $(OBJ_DIR)/main.o

# Rule to build object files.
$(OBJ_DIR)/%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: clean

# Clean up the object files.
clean:
	rm -f $(OBJ_DIR)/*.o
