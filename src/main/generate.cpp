/*
 * generate.cpp
 *
 * Date: 01/04/2025 18:18
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cstdlib>
#include <filesystem>  // Requires C++17.
#include <fstream>
#include <iostream>
#include <iomanip>
#include <random>
#include <string>

#include "../genetics/include/string.h"

int main(int argc, char *argv[]) {
  if (argc != 5) {
    std::cout << "Usage: " << argv[0];
    std::cout << " <abspath-for-generation-zero> ";
    std::cout << " <population-size>";
    std::cout << " <target-string-size>";
    std::cout << " <max-branch-depth>";
    std::cout << std::endl;
    return 1;
  }

  std::string directory_path   =           argv[1];
  int population_size          = std::stoi(argv[2]);
  int target_string_size       = std::stoi(argv[3]);
  int max_branch_depth         = std::stoi(argv[4]);

  genetics::String generator(target_string_size, max_branch_depth);

  // Create the directory if it does not exist.
  if (!std::filesystem::exists(directory_path)) {
    std::cout << "Directory does not exist. Creating directory: " << directory_path << std::endl;
    if (!std::filesystem::create_directories(directory_path)) {
      std::cerr << "Error creating directory: " << directory_path << std::endl;
      return 1;
    }
  }

  // Initialise random number generator for angles.
  std::random_device rd;
  std::mt19937 rng(rd());
  std::uniform_real_distribution<float> angle_distribution(0.0, 180.0);
  std::uniform_real_distribution<float> angle_d_distribution(0.0, 30.0);

  // Loop through population size and generate random strings.
  for (int i = 0; i < population_size; ++i) {
    std::string random_string = generator.get_random_string();

    // Generate random angle and angle increment.
    float angle   = angle_distribution(rng);
    float angle_d = angle_d_distribution(rng);

    // Construct filename based on index.
    std::string filename = directory_path + "/g0_" + std::to_string(i) + ".lsys";

    // Create and open the file.
    std::ofstream file(filename);
    if (!file) {
      std::cerr << "Error opening file: " << filename << std::endl;
      return 1;
    }

    // Write header to the file: a=(x, y).
    file << "a=(";
    file << std::fixed << std::setprecision(2) << angle << ", ";
    file << std::fixed << std::setprecision(2) << angle_d;
    file << ")\n";

    // Write the random string.
    file << random_string << std::endl;

    // Close the file.
    file.close();
  }

  std::cout << "Generation of random individuals complete!" << std::endl;
  return 0;
}

