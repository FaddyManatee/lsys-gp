/*
 * main.cpp
 *
 * Date: 10/02/2025 16:20
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cstring>
#include <exception>
#include <iostream>
#include <ostream>

#include "../genetics/include/evolver.h"
#include "../genetics/include/string.h"

int main(int argc, char *argv[]) {
  if (argc != 3) {
    std::cout << "Usage: " << argv[0];
    std::cout << " <abspath-to-generation-zero> ";
    std::cout << " <abspath-to-config-file>";
    std::cout << std::endl;
    return 1;
  }

  // Test rewritten string generation and print result for now...
  genetics::String string(100, 5);
  std::cout << string.get_random_string() << std::endl;

  try {
    // Initialise the genetic programming framework with the given configuration file.
    auto gp_framework = genetics::Evolver(argv[1], argv[2]);

    // Start the evolution process.
    gp_framework.start();
        
    // Test visualisation.
    gp_framework.DEBUG_visualise_fittest();
  }
  catch (const std::exception& e) {
    std::cerr << "Error during evolution: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}

