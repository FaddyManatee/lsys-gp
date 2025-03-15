/*
 * file.cpp
 *
 * Date: 12/02/2025 13:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cstddef>
#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>  // Requires C++17.
#include "../../include/file.h"
#include "../../include/symbols.h"

namespace fs = std::filesystem;

namespace genetics {
  namespace file {
    void parse_tuple(const std::string& str, float& first, float& second) {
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

    Result parse_file(const File& file) {
      std::istringstream stream(file.content);
      std::string line;
      Result result;

      // Read the header line with length.
      while (std::getline(stream, line)) {
        if (line.empty())
          continue;
      
        size_t pos = line.find("l=");
        // If pos is not npos=-1 (largest size_t), then a substring was found.
        if (pos != std::string::npos) {
          std::string length_string = line.substr(pos + 2);  // Skip l=
          result.length = std::stof(length_string);
          break;
        }
      }

      // Read the header line with angle.
      while (std::getline(stream, line)) {
        if (line.empty()) continue;  // Skip empty lines.
      
        size_t pos = line.find("a=");
        // If pos is not npos=-1 (largest size_t), then a substring was found.
        if (pos != std::string::npos) {
          std::string angle_tuple = line.substr(pos + 2);  // Skip a=
          parse_tuple(angle_tuple, result.angle, result.angle_d);
          break;
        }
      }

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
  
    std::vector<File> read_all_files(const std::string& directory_path) {
      std::vector<File> files;

      try {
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
}

