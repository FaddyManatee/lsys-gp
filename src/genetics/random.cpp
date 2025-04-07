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
  std::random_device genetics::Random::rd;
  std::mt19937 genetics::Random::rng(genetics::Random::rd());

  int Random::random_int() {
    std::uniform_int_distribution<int> dist;
    return dist(rng);
  }

  int Random::random_int(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng);
  }

  float Random::random_float(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng);
  }
}

