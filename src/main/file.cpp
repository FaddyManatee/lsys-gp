/*
 * file.cpp
 *
 * Date: 12/02/2025 13:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <filesystem>  // Requires C++17.
#include "file.h"

namespace fs = std::filesystem;

namespace file {
  std::vector<File> read_all_files(const std::string& directory_path) {
    std::vector<File> files;

    try {
      // Iterate through the directory.
      for (const auto& entry : fs::directory_iterator(directory_path)) {
        if (entry.is_regular_file()) {
          std::ifstream file(entry.path());

          if (!file.is_open()) {
            std::cerr << "Unable to open file: " << entry.path() << std::endl;
            continue;
          }

          File f;
          f.name = entry.path().stem().string();
          // f.name = entry.path().filename().string();
                
          // Read the entire file.
          std::stringstream buffer;
          buffer << file.rdbuf();
          f.content = buffer.str();
                
          file.close();
          files.push_back(f);
        }
      }
    } 
    catch (const std::exception& e) {
      std::cerr << "Error reading directory: " << e.what() << std::endl;
    }

    return files;
  }
}
