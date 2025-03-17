/*
 * generation.cpp
 *
 * Date: 17/03/2025 02:37
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstddef>
#include <exception>
#include <filesystem>  // Requires C++17.
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "../../include/generation.h"
#include "../../include/symbols.h"

namespace fs = std::filesystem;

namespace genetics {
  struct File {
    std::string name;
    std::string content;
  };

  struct FileResult {
    float angle;
    float angle_d;
    std::string string;
  };

  void Generation::parse_tuple(const std::string& str, float& first, float& second) {
    size_t start = str.find('(');
    size_t end   = str.find(')');

    if (start == std::string::npos || end == std::string::npos)
      return;

    // Extract content between parentheses.
    std::string tuple = str.substr(start + 1, end - start - 1);
    size_t comma_pos = tuple.find(',');

    if (comma_pos != std::string::npos) {
      // Split the string by the comma and convert to floats.
      first  = std::stof(tuple.substr(0, comma_pos));
      second = std::stof(tuple.substr(comma_pos + 1));
    }
  }

  FileResult Generation::parse_file(const File& file) {
    std::istringstream stream(file.content);
    std::string line;
    FileResult result;

    // Read the header line with angle.
    bool angle_found = false;
    while (std::getline(stream, line)) {
      if (line.empty()) continue;  // Skip empty lines.

      size_t pos = line.find("a=");
      if (pos != std::string::npos) {
        std::string angle_tuple = line.substr(pos + 2);  // Skip a=

        try {
          parse_tuple(angle_tuple, result.angle, result.angle_d);
          angle_found = true;
          break;
        }
        catch (const std::exception& e) {
          std::cerr << "Error parsing angle in file " << file.name << ": " << e.what() << std::endl;
          throw;
        }
      }
    }

    if (!angle_found)
      std::cerr << "Warning: No valid angle found in file " << file.name << std::endl;

    // Read the generated L-system string.
    while (std::getline(stream, line)) {
      if (!line.empty()) {
        // Replace expansion variables with a single draw command 'F'.
        for (char &c : line) {
          if (c >= 'A' && c <= 'Z')
            c = symbol::MOVE_FORWARD;
        }
        result.string = line;
        break;
      }
    }
    return result;
  }

  std::vector<File> Generation::read_all_files(const std::string& directory_path) {
    std::vector<File> files;

    try {
      if (!fs::exists(directory_path)) {
        std::cerr << "Directory does not exist: " << directory_path << std::endl;
        return files;  // Return empty list of files.
      }

      for (const auto& entry : fs::directory_iterator(directory_path)) {
        if (entry.is_regular_file()) {
          std::ifstream file(entry.path());

          if (!file.is_open()) {
            std::cerr << "Unable to open file: " << entry.path() << std::endl;
            continue;
          }

          File f;
          f.name = entry.path().stem().string();
          //f.name = entry.path().filename().string();
                
          // Read the entire file.
          std::stringstream buffer;
          buffer << file.rdbuf();
          f.content = buffer.str();
              
          file.close();
          files.push_back(f);
        }
      }

      if (files.empty()) {
        std::cerr << "No valid files found in directory: " << directory_path << std::endl;
        throw std::invalid_argument("No files found in the specified directory!");
      }
    } 
    catch (const fs::filesystem_error& e) {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
        throw;
    }
    catch (const std::exception& e) {
        std::cerr << "Error reading directory: " << e.what() << std::endl;
        throw;
    }

    return files;
  }

  void Generation::compute_average_fitness() {
    float sum_fitness = 0.f;
    for (auto tree : this->individuals)
      sum_fitness += tree->get_fitness().get_score(); 
    this->average_fitness = sum_fitness / this->individuals.size();
  }

  void Generation::sort_by_fittest() {
    // Sort the individuals based on their fitness score in descending order.
    std::sort(this->individuals.begin(), this->individuals.end(), 
      [](auto a, auto b) {
        return a->get_fitness().get_score() > b->get_fitness().get_score();
      });  
  }

  Generation::Generation(const std::string& directory_path) {
    std::vector<File> files;

    try {
      files = this->read_all_files(directory_path);
        
      // For each file, separate the header from the string.
      for (const auto& file : files) {
        try {
          FileResult r = parse_file(file);

          auto tree = new Tree(r.string, 4.f, 20.f, 10.f);
          std::cout << "Name: "     << file.name                       << std::endl;
          std::cout << "Nodes: "    << tree->get_n_nodes()             << std::endl;
          std::cout << "Branches: " << tree->get_n_branches()          << std::endl;
          std::cout << "Fitness: "  << tree->get_fitness().get_score() << std::endl;
          std::cout << "Strahler: " << tree->get_strahler()            << std::endl;

          std::string rebuilt = tree->get_lsystem_string();  
          if (rebuilt == r.string)
            std::cout << "Successful reconstruction!" << std::endl;
          else
            std::cout << "Reconstruction failed!" << std::endl;
          std::cout << std::endl;

          this->individuals.push_back(tree);
        }
        catch (const std::exception& e) {
          std::cerr << "Error processing file " << file.name << ": " << e.what() << std::endl;
        }
      }
      this->compute_average_fitness();
      this->sort_by_fittest();
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading initial generation: " << e.what() << std::endl;
      throw;
    }
  }

  Generation::Generation(const std::vector<Tree const *>& trees) {
    this->individuals = trees;
    this->compute_average_fitness();
    this->sort_by_fittest();
  }

  std::vector<Tree const *> Generation::get_individuals() const {
    return this->individuals;
  }

  std::vector<Tree const *> Generation::get_fittest_individuals(int n) const {
    std::vector<Tree const *> fittest;

    for (int i = 0; i < n && i < this->individuals.size(); ++i)
      fittest.push_back(this->individuals.at(i));
    return fittest;
  }

  float Generation::get_average_fitness() const {
    return this->average_fitness;
  }
}

