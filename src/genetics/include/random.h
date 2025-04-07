/*
 * random.h
 *
 * Date: 07/04/2025 16:25
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef RANDOM_H
#define RANDOM_H

#include <random>

namespace genetics {
  class Random {
    public:
    // Generate a random integer.
    static int random_int();

    // Generate a random integer within a given range.
    static int random_int(int min, int max);

    // Generate a random float within a given range.
    static float random_float(float min, float max); 

    private:
      Random() = delete;

      static std::random_device rd;
      static std::mt19937 rng; 
  };
}

#endif  // RANDOM_H

