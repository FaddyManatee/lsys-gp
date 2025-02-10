/*
 * main.cpp
 *
 * Date: 10/02/2025 16:20
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <fstream>
#include <iostream>
#include <sstream>

#include "parser.h"


int main (int argc, char *argv[]) {
  std::ifstream file(argv[1]);

  if (!file.is_open()) {
    std::cerr << "Unable to open file: " << argv[1] << std::endl;
    return 1;
  }

  // Read file contents.
  std::stringstream buffer;
  std::string contents;
  buffer << file.rdbuf();
  contents = buffer.str();
  file.close();

  // Parse file contents.
  parser::Result r = parser::parse(contents);

  // Create a tree representation of the L-system string.
  // Add the tree representation and string into a family tree/graph data structure.
  // Send the family tree/graph into the GA.
  return 0;
}
