/*
 * evolve.cpp
 *
 * Date: 10/02/2025 16:20
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <exception>
#include <iostream>
#include <ostream>

#include "../genetics/include/evolver.h"

int main(int argc, char *argv[]) {
  if (argc != 4) {
    std::cout << "Usage: " << argv[0];
    std::cout << " <path-to-generation-zero>";
    std::cout << " <path-to-config-file>";
    std::cout << " <path-for-results>";
    std::cout << std::endl;
    return 1;
  }

  try {
    // Initialise the genetic programming framework with the given configuration file.
    auto gp_framework = genetics::Evolver(argv[1], argv[2]);

    // Start the evolution process.
    gp_framework.start();
        
    // Test visualisation.
    gp_framework.visualise_fittest();

    // Save results to the provided directory.
    gp_framework.save_results(argv[3]);
  }
  catch (const std::exception& e) {
    std::cerr << "Error during evolution: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}

