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
#include "../../include/evolver.h"
#include "../../include/file.h"
#include "../../include/graphics.h"

namespace genetics {
  struct Generation {
    std::vector<Tree*> individuals;
    std::vector<Tree*> optimal;
    float average_fitness;
  };

  void Evolver::compute_average_fitness(Generation& generation) {
    float sum_fitness = 0.f;
    for (auto tree : generation.individuals)
      sum_fitness += tree->get_fitness().get_score(); 
    generation.average_fitness = sum_fitness / generation.individuals.size();
  }

  void Evolver::find_fittest(Generation& generation) {
    int n_solutions = this->config->get_n_solutions();
    for (int i = 0; i < n_solutions && i < generation.individuals.size(); ++i)
      generation.optimal.push_back(generation.individuals.at(i));
  }

  Tree *Evolver::host_selection_tournament(const Generation& generation, int size) {
    Tree *winner;

    // Seed the random number generator using the current time.
    std::srand(std::time(0));
    
    // Select a random subset of individuals from the generation.
    std::vector<Tree*> subset;
    for (int i = 0; i < size; ++i) {
      int index = std::rand() % generation.individuals.size();
      subset.push_back(generation.individuals.at(index));
    }

    // Find the fittest individual in this subset.
    winner = *std::max_element(subset.begin(), subset.end(), 
      [](Tree *a, Tree *b) {
        return a->get_fitness().get_score() < b->get_fitness().get_score();
      });

    return winner;
  }
  
  Evolver::Evolver(const std::string& path_gen_zero, const std::string& path_config) {
    std::vector<file::File> files = file::read_all_files(path_gen_zero);

    try {
      this->config = new Config(path_config);
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading configuration file: " << e.what() << std::endl;
      throw;
    }

    auto gen_zero = Generation();

    // For each file, seperate the header from the string.
    for (const auto& file : files) {
      file::Result r = file::parse_file(file);

      auto tree = new Tree(r.string, 4.f, 20.f, 10.f);
      std::cout << "Name: "     << file.name                       << std::endl;
      std::cout << "Nodes: "    << tree->get_n_nodes()             << std::endl;
      std::cout << "Branches: " << tree->get_n_branches()          << std::endl;
      std::cout << "Fitness: "  << tree->get_fitness().get_score() << std::endl;
      std::cout << "Strahler: " << tree->get_strahler()            << std::endl;

      std::string rebuilt = tree->get_lsystem_string();  
      if (rebuilt == r.string)
        std::cout << "Successful reconstruction!" << std::endl;
      else
        std::cout << "Reconstruction failed!" << std::endl;
      std::cout << std::endl;
      
      gen_zero.individuals.push_back(tree);
    }

    this->generations.push_back(gen_zero);
    this->gen_n = 0;
  }

  void Evolver::start() {
    auto generation = this->generations.at(this->gen_n);

    // Sort individuals by fitness in descending order.
    std::sort(generation.individuals.begin(), generation.individuals.end(), 
      [](Tree *a, Tree *b) {
        return a->get_fitness().get_score() > b->get_fitness().get_score();
      });

    this->compute_average_fitness(generation);
    this->find_fittest(generation);
    
    auto parent = this->host_selection_tournament(generation, 4);
    std::cout << "Average fitness: " << generation.average_fitness << std::endl;
    std::cout << "Selected tree with fitness: " << parent->get_fitness().get_score() << std::endl;
  }

  int Evolver::DEBUG_visualise() {
    auto tree = this->generations.at(0).individuals.at(2);
    return graphics::visualise(tree->get_vertices(), 800, 600);
  }

  Evolver::~Evolver() {
    delete this->config;
    for (auto generation : this->generations) {
      for (auto tree : generation.individuals)
        delete tree;
    }
  }
}

