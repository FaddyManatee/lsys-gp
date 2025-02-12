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
#include "file.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Usage: " << argv[0] << " <abspath-to-lsystem-strings>" << std::endl;
    return 0;
  }

  std::string directory_path = argv[1];
  std::vector<file::File> files = file::read_all_files(directory_path);

  // For each file, seperate the header from the string.
  for (const auto& file : files) {
    // Create an abstract L-system tree for each file.
    // Add the tree representation into the family "tree" (graph).
    std::cout << file.name << std::endl;
  }

  // Initiate the genetic algorithm.
  return 0;
}

