# Top-level (Master) Makefile

# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g

# Directories.
OBJ_DIR  = obj
BIN_DIR  = bin
MAIN_DIR = src/main
GA_DIR   = src/ga
VIS_DIR  = src/graphics

# Output executable name.
EXE = $(BIN_DIR)/lsys-ga


OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/file.o $(OBJ_DIR)/tree.o $(OBJ_DIR)/graphics.o

# Default target.
all: $(EXE)

# Rule to build the executable.
$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to build object files.
$(OBJ_DIR)/%.o: $(MAIN_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(GA_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(VIS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create necessary directories.
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Clean up the build.
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/lsys-ga

.PHONY: all clean
