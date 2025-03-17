/*
 * evolver.cpp
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <ostream>
#include "../../include/evolver.h"
#include "../../include/generation.h"
#include "../../include/graphics.h"

namespace genetics {
  Tree *Evolver::host_selection_tournament() {
    Tree *winner;

    auto generation = this->generations.at(this->current_generation);
    
    // Select a random subset of individuals from the generation.
    std::vector<Tree*> subset;
    for (int i = 0; i < this->config->get_tournament_size(); ++i) {
      int index = std::rand() % generation.get_individuals().size();
      subset.push_back(generation.get_individuals().at(index));
    }

    // Find the fittest individual in this subset.
    winner = *std::max_element(subset.begin(), subset.end(), 
      [](Tree *a, Tree *b) {
        return a->get_fitness().get_score() < b->get_fitness().get_score();
      });

    return winner;
  }
  
  Evolver::Evolver(const std::string& path_gen_zero, const std::string& path_config) {
    try {
      // Load the configuration file.
      this->config = new Config(path_config);
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading configuration file: " << e.what() << std::endl;
      throw;
    }

    try {
      // Load the initial generation (first batch of trees/files).
      auto gen_zero = Generation(path_gen_zero);
      this->generations.push_back(gen_zero);

      // Get the number of trees in the initial generation.
      int n_trees = gen_zero.get_individuals().size();

      // Check if the tournament size is valid (not greater than the number of trees).
      int tournament_size = this->config->get_tournament_size();
      if (tournament_size > n_trees) {
        std::cerr << "Tournament size (" << tournament_size << ") cannot be ";
        std::cerr << "greater than the number of trees in the initial ";
        std::cerr << "generation (" << n_trees << ")";
        std::cerr << std::endl;     
        throw std::invalid_argument("Tournament size exceeds number of available trees!");
      }
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading initial generation: " << e.what() << std::endl;
      throw;
    }

    // Seed the random number generator using the current time.
    std::srand(std::time(0));

    this->current_generation = 0;
  }

  void Evolver::start() {
    // Continue until we have either reached desired fitness or have reached the max generation.
    int max_fitness = this->config->get_target_fitness();
    int max_gen = this->config->get_max_generations();

    Tree *fittest = this->generations.at(0).get_individuals().at(0);

    while (this->current_generation < max_gen && fittest->get_fitness().get_score() < max_fitness) {
      std::vector<Tree*> next_individuals;
      // Iterate over all indiviudals.
        // Choose 1 of 3 genetic operations (with probability):
          // 1. Reproduce (Copy into next generation).
          // 2. Crossover (Swap-in subtree from another individual).
          // 3. Mutation. (Mutate part of the tree).

      // Add the result to the next generation.
      auto next = Generation(next_individuals);
      this->generations.push_back(next);
      this->current_generation++;
    }
  }

  int Evolver::DEBUG_visualise() {
    // Render the fittest individual of generation 0.
    auto tree = this->generations.at(0).get_individuals().at(0);
    return graphics::visualise(tree->get_vertices(), 800, 600);
  }

  Evolver::~Evolver() {
    delete this->config;
    for (auto generation : this->generations) {
      for (auto tree : generation.get_individuals())
        delete tree;
    }
  }
}

