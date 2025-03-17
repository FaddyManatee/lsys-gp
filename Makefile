# Top-level (Master) Makefile

# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g

# Directories.
OBJ_DIR  		 = obj
BIN_DIR  		 = bin
MAIN_DIR 		 = src/main
GENETICS_DIR = src/genetics
VISUALS_DIR  = src/graphics

# Output executable name.
EXE = $(BIN_DIR)/lsys-gp

OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/generation.o $(OBJ_DIR)/tree.o \
      $(OBJ_DIR)/evolver.o $(OBJ_DIR)/config.o \
			$(OBJ_DIR)/fitness.o $(OBJ_DIR)/graphics.o

# Default target.
all: $(EXE)

# Rule to build the executable.
$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to build object files.
$(OBJ_DIR)/%.o: $(MAIN_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(GENETICS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(VISUALS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create necessary directories.
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Clean up the build.
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/lsys-gp

.PHONY: all clean
