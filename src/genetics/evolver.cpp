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
#include <random>
#include <ostream>

#include "include/evolver.h"
#include "../graphics/include/graphics.h"

namespace genetics {
  const Tree *Evolver::host_selection_tournament() {
    auto individuals = this->generations.at(this->gen_n)->get_individuals();
    
    // Select a random subset of individuals from the generation.
    std::vector<const Tree *> subset;
    for (int i = 0; i < this->config->get_tournament_size(); ++i) {
      int index = std::rand() % individuals.size();
      subset.push_back(individuals.at(index));
    }

    // Find the fittest individual in this subset.
    auto winner = *std::max_element(subset.begin(), subset.end(), 
      [](const auto& a, const auto& b) {
        return a->get_fitness().get_score() < b->get_fitness().get_score();
      });

    return winner;
  }

  const Tree *Evolver::handle_reproduce() {
    //std::cout << "Reproduce!" << std::endl;
    auto parent = host_selection_tournament();
    return new Tree(*parent, false);
  }

  const Tree *Evolver::handle_crossover() {
    //std::cout << "Crossover!" << std::endl;
    auto parent_one = host_selection_tournament();
    auto parent_two = host_selection_tournament();
    return new Tree(*parent_one, *parent_two);
  }

  const Tree *Evolver::handle_mutation() {
    int mutation_target_length = this->config->get_mutation_target_length();
    int mutation_max_branch_depth = this->config->get_mutation_max_branch_depth();

    //std::cout << "Mutate!" << std::endl;
    auto parent = host_selection_tournament();
    return new Tree(*parent, true, mutation_target_length, mutation_max_branch_depth);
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
      auto gen_zero = new Generation(path_gen_zero);
      this->generations.push_back(gen_zero);

      // Get the number of trees in the initial generation.
      int n_trees = gen_zero->get_individuals().size();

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
    // We are currently in generation 0.
    this->gen_n = 0;
  }

  void Evolver::start() {
    int target = this->config->get_target_fitness();
    int max_gen = this->config->get_max_generations();

    // Get genetic operation probabilities from the config.
    float p_reproduce = this->config->get_reproduce_chance();
    float p_crossover = this->config->get_crossover_chance();
    float p_mutation  = this->config->get_mutation_chance();

    auto fittest = this->generations.at(0)->get_individuals().at(0);

    // Initialise random number generator over a uniform distribution.
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_real_distribution<float> uniform_distribution(0.0, 1.0);  // [0..1)

    // Repeat until either the target fitness or maximum generation has been reached.
    while (this->gen_n < max_gen && fittest->get_fitness().get_score() < target) {
      auto individuals = this->generations.at(this->gen_n)->get_individuals();

      std::vector<const Tree *> next_individuals;

      for (int i = 0; i < individuals.size(); ++i) {
        float random = uniform_distribution(rng);

        if (random < p_reproduce) {
          next_individuals.push_back(this->handle_reproduce());
        }
        else if (random < p_reproduce + p_crossover) {
          next_individuals.push_back(this->handle_crossover());
        }
        else if (random < p_reproduce + p_crossover + p_mutation) {
          next_individuals.push_back(this->handle_mutation());
        }
      }

      auto next_generation = new Generation(next_individuals);
      this->generations.push_back(next_generation);

      fittest = next_generation->get_individuals().at(0);

      // Print the average fitness for now.
      std::cout << next_generation->get_average_fitness().get_score() << std::endl;

      this->gen_n++;
    }
  }

  int Evolver::DEBUG_visualise() {
    // Visualise an indiviudual from the first generation.
    auto tree = this->generations.at(0)->get_individuals().at(0);
    return graphics::visualise(tree->get_vertices(), graphics::ViewMode::HIGHLIGHTED);
  }

  int Evolver::DEBUG_visualise_fittest() {
    const Tree *fittest = nullptr;
    float highest_fitness = -999999.0f;

    for (const auto& generation : this->generations) {
      auto individual = generation->get_individuals().at(0);

      // Compare the fitness of this individual with the current fittest.
      if (individual != nullptr && individual->get_fitness().get_score() > highest_fitness) {
        fittest = individual;
        highest_fitness = individual->get_fitness().get_score();
      }
    }
    std::cout << "Visualised fittest individual: " << highest_fitness << std::endl;

    return graphics::visualise(fittest->get_vertices(), graphics::ViewMode::HIGHLIGHTED);
  }

  Evolver::~Evolver() {
    delete this->config;
    for (auto generation : this->generations)
      delete generation;
  }
}

