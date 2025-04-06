/*
 * string.h
 *
 * Date: 01/04/2025 10:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef STRING_H
#define STRING_H

#include <random>
#include <string>

namespace genetics {
  class String {
    public:
      String(int target_length, int max_branch_depth);

      std::string get_random_string();

    private:
      int         target_length;
      int         max_branch_depth;
      std::string string;

      std::mt19937 rng;
      std::uniform_int_distribution<int> uniform_distribution_0_1;
      std::uniform_int_distribution<int> uniform_distribution_0_2;

      std::string random_branch(int depth);
      std::string random_sequence(int depth);
      std::string random_rotation_sequence();
  };
}

#endif  // STRING_H

