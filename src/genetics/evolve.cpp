/*
 * evolve.cpp
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>
#include "../../include/evolve.h"
#include "../../include/file.h"
#include "../../include/graphics.h"

namespace genetics {
  Evolve::Evolve(const std::string& path) {
    std::vector<file::File> files = file::read_all_files(path);

    // For each file, seperate the header from the string.
    for (const auto& file : files) {
      file::Result r = file::parse_file(file);

      Tree *tree = new Tree(r.string, 4.f, 20.f, 0.5f);
      std::cout << "Name:"      << file.name              << std::endl;
      std::cout << "Nodes: "    << tree->get_n_nodes()    << std::endl;
      std::cout << "Branches: " << tree->get_n_branches() << std::endl;
      std::cout << "Strahler: " << tree->get_strahler()   << std::endl;

      std::string rebuilt = tree->get_lsystem_string();  
      if (rebuilt == r.string)
        std::cout << "Successful reconstruction!" << std::endl;
      else
        std::cout << "Reconstruction failed!" << std::endl;
      std::cout << std::endl;

      this->gen_zero.push_back(tree);
    }
  }

  int Evolve::DEBUG_visualise() {
    return graphics::visualise(gen_zero.at(0)->get_vertices(), 800, 600);
  }

  Evolve::~Evolve() {
    for (auto tree : this->gen_zero)
      delete tree;
  }
}

