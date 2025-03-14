/*
 * main.cpp
 *
 * Date: 10/02/2025 16:20
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>
#include <ostream>
#include "../../include/file.h"
#include "../../include/tree.h"
#include "../../include/graphics.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Usage: " << argv[0] << " <abspath-to-lsystem-strings>" << std::endl;
    return 0;
  }

  std::string directory_path = argv[1];
  std::vector<file::File> files = file::read_all_files(directory_path);

  std::vector<genetics::Tree*> gen_zero;

  // For each file, seperate the header from the string.
  for (const auto& file : files) {
    file::Result r = file::parse_file(file);

    std::cout << file.name << std::endl;
    std::cout << "Length: " << r.length << std::endl;
    std::cout << "Angle: (" << r.angle << ", " << r.angle_d << ")" << std::endl;

    genetics::Tree *tree = new genetics::Tree(r.string, 4.f, 20.f, 0.5f);
    std::cout << "Nodes: "    << tree->get_n_nodes()    << std::endl;
    std::cout << "Branches: " << tree->get_n_branches() << std::endl;
    std::cout << "Strahler: " << tree->get_strahler()   << std::endl;

    //std::cout << r.string << std::endl << std::endl;
    std::string rebuilt = tree->get_lsystem_string();
    //std::cout << rebuilt << std::endl;
    
    if (rebuilt == r.string) {
      std::cout << "Successful reconstruction!" << std::endl;
    }
    else {
      std::cout << "Reconstruction failed!" << std::endl;
    }
    std::cout << std::endl;

    gen_zero.push_back(tree);

    // Add the tree representation into the family "tree" (graph).
  }

  // Test visualisation.
  graphics::visualise(gen_zero.at(3)->get_vertices(), 800, 600);

  // Clean up.
  for (auto tree : gen_zero)
    delete tree;

  // Initialise the genetic algorithm.
  return 0;
}

