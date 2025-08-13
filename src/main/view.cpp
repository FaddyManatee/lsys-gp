/*
 * view.cpp
 *
 * Date: 07/08/2025 16:06
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>

#include "../genetics/include/tree.h"
#include "../graphics/include/graphics.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Usage: " << argv[0];
    std::cout << " <path-to-lsys-file>";
    std::cout << std::endl;
    return 1;
  }

  std::string filepath = argv[1];

  try {
    auto tree = genetics::Tree(argv[1], 4.0f);

    std::cout << "Visualising...\n" << std::endl;
    std::cout << tree.get_stats()   << std::endl;
   
    graphics::Graphics renderer;
    return renderer.visualise(tree);
  }
  catch (const std::exception& e) {
    std::cerr << "Failed to load tree from file: " << e.what() << "\n";
    return 1;
  }
}

