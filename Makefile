# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw
DEBUG_CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g -pg

# Directories.
OBJ_DIR  		  = obj
BIN_DIR  		  = bin
MAIN_DIR 		  = src/main
GENETICS_DIR  = src/genetics
GRAPHICS_DIR  = src/graphics

# Output executable names.
EXE = $(BIN_DIR)/lsys-gp
DEBUG_EXE = $(BIN_DIR)/lsys-gp-debug

OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/generation.o $(OBJ_DIR)/tree.o \
      $(OBJ_DIR)/string.o $(OBJ_DIR)/evolver.o $(OBJ_DIR)/config.o \
			$(OBJ_DIR)/fitness.o $(OBJ_DIR)/graphics.o $(OBJ_DIR)/camera.o

# Default target: build standard executable.
all: $(EXE)

# Debug target: build debug executable.
debug: CXXFLAGS = $(DEBUG_CXXFLAGS)
debug: $(DEBUG_EXE)

# Rule to build the standard executable.
$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rule to build the debug executable.
$(DEBUG_EXE): $(OBJ)
	$(CXX) $(DEBUG_CXXFLAGS) -o $@ $^

# Rules to build object files, applying debug flags if needed.
$(OBJ_DIR)/%.o: $(MAIN_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(GENETICS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(GRAPHICS_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create necessary directories.
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Clean up the build.
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/lsys-gp $(BIN_DIR)/lsys-gp-debug

.PHONY: all clean debug

