/*
 * generation.h
 *
 * Date: 17/03/2025 02:37
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef GENERATION_H
#define GENERATION_H

#include <string>
#include <vector>
#include "tree.h"

namespace genetics {
  struct File;
  struct FileResult;
  
  class Generation {
    public:
      Generation(const std::string& directory_path);
      Generation(const std::vector<Tree const *>& trees);

      float get_average_fitness() const;

      std::vector<Tree const *> get_individuals() const;
      std::vector<Tree const *> get_fittest_individuals(int n) const;

    private:
      std::vector<Tree const *> individuals;
      float average_fitness;

      void sort_by_fittest();
      void compute_average_fitness();
      void parse_tuple(const std::string& str, float& first, float& second);
      FileResult parse_file(const File& file);
      std::vector<File> read_all_files(const std::string& directory_path);
  };
}

#endif  // GENERATION_H

