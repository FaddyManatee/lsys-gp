/*
 * random.cpp
 *
 * Date: 07/04/2025 16:25
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include "include/random.h"

namespace genetics {
  std::mt19937& get_rng() {
    static thread_local std::mt19937 rng{std::random_device{}()};
    return rng;
  }

  int Random::random_int() {
    std::uniform_int_distribution<int> dist;
    return dist(get_rng());
  }

  int Random::random_int(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(get_rng());
  }

  float Random::random_float(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(get_rng());
  }
}

