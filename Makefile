# Directories to be created.
OBJ_DIR = obj
BIN_DIR = bin

# Ensure that the obj/ and bin/ directories exist before any target is built.
.PHONY: ensure_dirs
ensure_dirs:
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Targets.
lsys-gp: ensure_dirs
	make -f src/Makefile.lsys-gp

lsys-gp-debug: ensure_dirs
	make -f src/Makefile.lsys-gp debug

lsys-gen: ensure_dirs
	make -f src/Makefile.lsys-gen

lsys-gen-debug: ensure_dirs
	make -f src/Makefile.lsys-gen debug

lsys-view: ensure_dirs
	make -f src/Makefile.lsys-view

lsys-view-debug: ensure_dirs
	make -f src/Makefile.lsys-view debug

all: ensure_dirs
	make -f src/Makefile.lsys-gp
	make -f src/Makefile.lsys-gen
	make -f src/Makefile.lsys-view

debug: ensure_dirs
	make -f src/Makefile.lsys-gp debug
	make -f src/Makefile.lsys-gen debug

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR)

.PHONY: lsys-gp lsys-gp-debug lsys-gen lsys-gen-debug lsys-view lsys-view-debug all debug clean
