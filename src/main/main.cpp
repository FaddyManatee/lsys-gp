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

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Usage: " << argv[0] << " <abspath-to-lsystem-strings>" << std::endl;
    return 0;
  }

  std::string directory_path = argv[1];
  std::vector<file::File> files = file::read_all_files(directory_path);

  // For each file, seperate the header from the string.
  for (const auto& file : files) {
    file::Result r = file::parse_file(file);

    std::cout << file.name << std::endl;
    std::cout << "Angle: (" << r.angle << ", " << r.angle_d << ")" << std::endl;
    std::cout << "Length: (" << r.length << ", " << r.length_d << ")" << std::endl;
    std::cout << "\n";

    // Create an abstract L-system tree for each file.
    // Add the tree representation into the family "tree" (graph).
  }

  // Initialise the genetic algorithm.
  return 0;
}

