# Evolutionary Optimisation of L-Systems for Procedural 3D Tree Modelling

This repository contains the source code developed for the BSc Computer Science final year project *Evolutionary Optimisation of L-Systems for Procedural 3D Tree Modelling* (COMP3931, University of Leeds, 2024/25).

The project investigates how genetic programming can evolve Lindenmayer system (L-system) strings to automatically generate lifelike 3D models of trees.

<img width="413" height="516" alt="screenshot_2025-09-29-011809" src="https://github.com/user-attachments/assets/4652a12a-2faf-4a27-8cad-c410ccfe6d6f" />

---

## Executables

* **`lsys-gen/`**
  Generates random, syntactically valid L-system strings, including metadata headers such as base angle and delta angle.
* **`lsys-gp/`**
  Genetic programming framework that applies selection, crossover, and mutation to evolve L-system strings. Logs per-metric fitness values for each generation.
* **`lsys-view/`**
  Visualises individuals in 3D to validate structure, Strahler order assignment, convex hull computation, and overall realism.

## Installation

### Requirements

* **C++17**
* **OpenMP** (for multithreaded fitness evaluation)
* **GLFW + OpenGL** (for 3D visualisation)

### Build Instructions

```bash
git clone https://github.com/uol-feps-soc-comp3931-project-2425/individual-project-FaddyManatee.git lsys-gp
cd lsys-gp
make lsys-gp && make lsys-gen && make lsys-view
```

Executables (`lsys-gen`, `lsys-gp`, `lsys-view`) will be built in the `bin/` directory.

---

## Usage

### Generate L-system strings

```bash
./bin/lsys-gen <path-for-generation-zero> <population-size> <target-string-size> <max-branch-depth>
```

`<path-for-generation-zero>`: the output folder (for `.lsys` string files).<br>
`<population-size>`: the number of strings to generate.<br>
`<target-string-size>`: soft cap on string lengths.<br>
`<max-branch-depth>`: hard cap on branch nesting depth.<br>

### Run genetic programming

```bash
./bin/lsys-gp <path-to-generation-zero> <path-to-config-file> <path-for-results>
```

`<path-to-generation-zero>`: the input folder of strings (generation 0).<br>
`<path-to-config-file>`: the configuration file (see [Configuration](#configuration) for an example).<br>
`<path-for-results>`: the output folder, recording fitness for all strings encountered and saves the best `n_solutions` strings.<br>

### Visualise trees

```bash
./bin/lsys-view <path-to-lsys-file>
```

`<path-to-lsys-file>`: the string to visualise in 3D (from the output of `lsys-gen` or `lsys-gp`).

#### Camera Controls
`W/S`: move the camera forward/backward.<br>
`A/D`: move the camera left/right.<br>
`Q/E`: move the camera down/up.<br>
`H`: view the convex hull.<br>
`1`: default view.<br>
`2`: genetic operator view.<br>
`3`: strahler view.<br>
`4`: branch view.


---

## Configuration
The project supports configuring parameters related to GP (i.e. genetic operator rates and tournament size) but does not yet currently support tuning of fitness parameters in the fitness function. Below is an example configuration file to use with `lsys-gp`:

```
# General settings.
n_solutions     = 1
max_generations = 200
tournament_size = 5

# Probabilities of choosing each genetic operation.
reproduce_chance = 0.3
crossover_chance = 0.6
mutation_chance  = 0.1

# Mutation string settings.
mutation_target_length = 200
mutation_max_branch_depth = 5
```

## License

Copyright © 2026 Thomas Morton. All rights reserved.

This project is available for personal, educational, research, and
non-commercial use with attribution to the original author.

You may use and study this project, but you may not redistribute modified
versions, remove attribution, or present the work as your own.

See the [LICENSE](LICENSE) file for full terms.
