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
#include "fitness.h"
#include "tree.h"

namespace genetics {
  struct File;
  struct FileResult;
  
  class Generation {
    public:
      // Create a generation using .lsys files from a directory path.
      Generation(const std::string& directory_path);
      // Create a generation using an existing collection of trees.
      Generation(const std::vector<Tree const *>& trees);
      ~Generation();

      Fitness get_average_fitness() const;

      std::vector<Tree const *> get_individuals() const;
      std::vector<Tree const *> get_fittest_individuals(int n) const;

    private:
      Fitness *average_fitness;
      std::vector<Tree const *> individuals;

      void sort_by_fittest();
      void compute_average_fitness();

      void parse_tuple(const std::string& str, float& first, float& second);
      FileResult parse_file(const File& file);
      std::vector<File> read_all_files(const std::string& directory_path);
  };
}

#endif  // GENERATION_H

