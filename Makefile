# Compiler and flags.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -g
OPTIMISED_CXXFLAGS = -std=c++17 -Wall -lGL -lGLU -lglfw -O3 -DNDEBUG

# Directories.
OBJ_DIR  		  = obj
BIN_DIR  		  = bin
MAIN_DIR 		  = src/main
GENETICS_DIR  = src/genetics
GRAPHICS_DIR  = src/graphics

# Output executable name.
EXE = $(BIN_DIR)/lsys-gp
OPTIMISED_EXE = $(BIN_DIR)/lsys-gp-opt

OBJ = $(OBJ_DIR)/main.o $(OBJ_DIR)/generation.o $(OBJ_DIR)/tree.o \
      $(OBJ_DIR)/evolver.o $(OBJ_DIR)/config.o \
			$(OBJ_DIR)/fitness.o $(OBJ_DIR)/graphics.o

# Default target.
all: $(EXE)

# Optimised target (no debugging, optimised for performance).
optimised: CXXFLAGS = $(OPTIMISED_CXXFLAGS)
optimised: $(OPTIMISED_EXE)

# Rule to build the optimised executable.
$(OPTIMISED_EXE): $(OBJ)
	$(CXX) $(OPTIMISED_CXXFLAGS) -o $@ $^

# Rule to build the executable.
$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

# Rules to build object files.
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
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/lsys-gp $(BIN_DIR)/lsys-gp-opt

.PHONY: all clean optimised

