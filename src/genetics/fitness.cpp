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
  float Fitness::compute_height_score(const Tree& tree) { 
    auto vertices = tree.get_vertices();

    float sum_y = 0.f;
    for (auto vertex : vertices)
      sum_y += vertex.position.y;

    return sum_y / vertices.size();
  }

  Fitness::Fitness(const Tree& tree) {
    this->height_score = this->compute_height_score(tree); 
  }

  Fitness::Fitness(const std::vector<const Tree *>& trees) {
    this->height_score = 0.0f;
    for (auto tree : trees) {
      this->height_score += tree->get_fitness().get_score();
    }
    this->height_score /= trees.size();
  }

  Fitness::Fitness(const Fitness& other) {
    this->height_score = other.height_score;
  }

  float Fitness::get_score() const {
    return this->height_score;
  }

  float Fitness::get_height_score() const {
    return this->height_score;
  }
}

