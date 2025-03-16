/*
 * evolver.cpp
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>
#include "../../include/evolver.h"
#include "../../include/file.h"
#include "../../include/graphics.h"

namespace genetics {
  struct Generation {
    std::vector<Tree*> individuals;
  };
  
  Evolver::Evolver(const std::string& path) {
    std::vector<file::File> files = file::read_all_files(path);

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
    auto generation = this->generations.at(this->gen_n).individuals;

    // ...
    for (auto tree : generation) {
      ; 
    }
  }

  int Evolver::DEBUG_visualise() {
    auto tree = this->generations.at(0).individuals.at(2);
    return graphics::visualise(tree->get_vertices(), 800, 600);
  }

  Evolver::~Evolver() {
    for (auto generation : this->generations) {
      for (auto tree : generation.individuals)
        delete tree;
    }
  }
}

