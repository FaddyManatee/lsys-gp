/*
 * fitness.cpp
 *
 * Date: 15/03/2025 03:38
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <iostream>
#include "../../include/fitness.h"

namespace genetics {
  float Fitness::height_score(Tree *tree) {
    
    auto vertices = tree->get_vertices();

    float sum_y = 0.f;
    for (auto vertex : vertices) {
      //std::cout << "(";
      //std::cout << vertex.position.x << ", ";
      //std::cout << vertex.position.y << ", ";
      //std::cout << vertex.position.z;
      //std::cout << ")" << std::endl;
      sum_y += vertex.position.y;
    }

    return sum_y / vertices.size();
  }

  float Fitness::evaluate_fitness(Tree *tree) {
    return height_score(tree);
  }
}

