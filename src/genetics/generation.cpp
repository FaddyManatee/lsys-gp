/*
 * generation.cpp
 *
 * Date: 17/03/2025 02:37
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include "include/generation.h"
#include "include/fitness.h"

namespace genetics {
  void Generation::sort_by_fittest() {
    // Sort the individuals based on their fitness score in descending order.
    std::sort(this->individuals.begin(), this->individuals.end(), 
      [](const auto& a, const auto& b) {
        return a->get_fitness().get_score() > b->get_fitness().get_score();
      });  
  }

  std::vector<const Tree*> Generation::get_individuals() const {
    return this->individuals;
  }

  std::vector<const Tree*> Generation::get_fittest_individuals(int n) const {
    std::vector<const Tree*> fittest;

    for (int i = 0; i < n && i < (int) this->individuals.size(); ++i)
      fittest.push_back(this->individuals.at(i));
    return fittest;
  }

  double Generation::get_average_fitness_score() const {
    return this->average_fitness_score;
  }

  Fitness Generation::get_average_fitness() const {
    return *this->average_fitness;
  }

  Generation::Generation(const std::string& directory_path) {
    this->average_fitness_score = 0.0;

    try { 
      // For each file, separate the header from the string. 
      for (const auto& entry : std::filesystem::directory_iterator(directory_path)) {
        if (!entry.is_regular_file())
          continue;

        auto file_path = entry.path();
        auto file_name = entry.path().filename().string();

        try {
          auto tree = new Tree(file_path, 4.0f);
          this->individuals.push_back(tree);

          std::cout << "Loaded: " << file_name << std::endl;
        }
        catch (const std::exception& e) {
          std::cerr << "Error processing file " << file_name << ": " << e.what() << std::endl;
        }
      }
      std::cout << std::endl;

      this->average_fitness = std::make_unique<Fitness>(this->individuals);
      for (const auto& tree : this->individuals)
        this->average_fitness_score += tree->get_fitness().get_score();
      this->average_fitness_score /= this->individuals.size();
      
      this->sort_by_fittest();
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading initial generation: " << e.what() << std::endl;
      throw;
    }
  }

  Generation::Generation(const std::vector<const Tree*>& trees) {
    this->average_fitness_score = 0.0;
    this->individuals = trees;
   
    this->average_fitness = std::make_unique<Fitness>(trees);
    for (const auto& tree : trees)
      this->average_fitness_score += tree->get_fitness().get_score();
    this->average_fitness_score /= trees.size();
    this->sort_by_fittest();
  }

  Generation::~Generation() {
    for (const auto& tree : this->individuals)
      delete tree;
  }
}

