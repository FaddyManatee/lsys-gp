/*
 * config.cpp
 *
 * Date: 17/03/2025 00:49
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include "../../include/config.h"

namespace genetics {
  int Config::parse_int(const std::string& value, const std::string& key) {
    try {
      size_t pos;
      int result = std::stoi(value, &pos);

      // Ensure there is no extra characters after the number.
      if (pos != value.size())
        throw std::invalid_argument("Invalid number format in configuration file for " + key);
      
      return result;
    }
    catch (const std::exception& e) {
      std::cerr << "Error parsing '" << key << "': " << e.what() << std::endl;
      throw;
    }
  }

  void Config::parse_config_file(const std::string& file_path) {
    std::ifstream file(file_path);

    if (!file.is_open())
      throw std::runtime_error("Could not open configuration file: " + file_path);

    std::string line;
    while (std::getline(file, line)) {
      // Remove leading and trailing whitespace.
      line.erase(0, line.find_first_not_of(" \t"));
      line.erase(line.find_last_not_of(" \t") + 1);

      // Skip empty lines or comments.
      if (line.empty() || line[0] == '#')
        continue;

      // Split the line into key-value pairs.
      std::istringstream stream(line);
      std::string key, value;

      // Read key.
      std::getline(stream, key, '=');

      // Remove extra whitespace around the key.
      key.erase(0, key.find_first_not_of(" \t"));
      key.erase(key.find_last_not_of(" \t") + 1);

      // Read value.
      std::getline(stream, value);
      value.erase(0, value.find_first_not_of(" \t"));
      value.erase(value.find_last_not_of(" \t") + 1);

      // Assign values based on the key.
      if (key == "n_solutions")
        this->n_solutions = parse_int(value, "n_solutions");
      else if (key == "max_generations")
        this->max_generations = parse_int(value, "max_generations");
      else if (key == "target_fitness")
        this->target_fitness = parse_int(value, "target_fitness");
      else if (key == "tournament_size")
        this->tournament_size = parse_int(value, "tournament_size");
      else
        std::cerr << "Unknown configuration key: " << key << std::endl;
    }

    // Ensure that all required fields have been loaded.
    if (this->n_solutions     <= 0 ||
        this->max_generations <= 0 ||
        this->target_fitness  <= 0 ||
        this->tournament_size <= 0)
    {
      throw std::runtime_error("Missing or invalid configuration values in the config file!");
    }
  }

  Config::Config(const std::string& config_file_path) {
    parse_config_file(config_file_path);
  }

  int Config::get_n_solutions() const {
    return this->n_solutions;
  }

  int Config::get_max_generations() const {
    return this->max_generations;
  }

  int Config::get_target_fitness() const {
    return this->target_fitness;
  }

  int Config::get_tournament_size() const {
    return this->tournament_size;
  }
}

