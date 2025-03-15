/*
 * file.h
 *
 * Date: 12/02/2025 13:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef FILE_H
#define FILE_H

#include <string>
#include <vector>

namespace genetics {
  namespace file {
    struct File {
      std::string name;
      std::string content;
    };

    struct Result {
      float length;
      float angle;
      float angle_d;
      std::string string;
    };

    Result parse_file(const File& file);
    std::vector<File> read_all_files(const std::string& directory_path);
  }
}

#endif  // FILE_H

