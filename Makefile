# Top-level (Master) Makefile

# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall

# Directories.
OBJ_DIR =  obj
BIN_DIR =  bin
MAIN_DIR = src/main

# Output executable name.
EXE = $(BIN_DIR)/lsys-ga

# Source files.
SRC = $(MAIN_DIR)/main.cpp $(MAIN_DIR)/file.cpp
OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/file.o

# Default target.
all: $(EXE)

# Rule to build the executable.
$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to build object files.
$(OBJ_DIR)/%.o: $(MAIN_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create necessary directories.
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Clean up the build.
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/lsys-ga

.PHONY: all clean
