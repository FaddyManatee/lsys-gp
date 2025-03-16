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
#include "../../include/evolver.h"

int main(int argc, char *argv[]) {
  if (argc != 2) {
    std::cout << "Usage: " << argv[0] << " <abspath-to-lsystem-strings>" << std::endl;
    return 0;
  }

  // Initialise the genetic programming framework.
  auto gp_framework = genetics::Evolver(argv[1], 1);

  // Start the evolution process.
  gp_framework.start();
  
  // Test visualisation (on the first tree).
  gp_framework.DEBUG_visualise();

  return 0;
}

