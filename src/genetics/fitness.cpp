/*
 * fitness.cpp
 *
 * Date: 15/03/2025 03:38
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include "../../include/fitness.h"
#include "../../include/tree.h"

namespace genetics {
  void Fitness::compute_height_score(Tree *tree) {
    
    auto vertices = tree->get_vertices();

    float sum_y = 0.f;
    for (auto vertex : vertices)
      sum_y += vertex.position.y;

    this->height_score = sum_y / vertices.size();
  }

  Fitness::Fitness(Tree *tree) {
    this->compute_height_score(tree); 
  }

  float Fitness::get_score() const {
    return this->height_score;
  }

  float Fitness::get_height_score() const {
    return this->height_score;
  }
}

