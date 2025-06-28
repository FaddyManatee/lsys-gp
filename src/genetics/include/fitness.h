/*
 * fitness.h
 *
 * Date: 15/03/2025 03:38
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef FITNESS_H
#define FITNESS_H

#include <utility>
#include <vector>
#include "../../math/vec3f.h"

namespace genetics {
  class Tree;

  struct Vertex;

  class Fitness {
    public:
      // Construct a Fitness object representing a single tree.
      Fitness(const Tree& tree);
      // Construct a Fitness object representing the average fitness for a collection of trees. 
      Fitness(const std::vector<const Tree*>& trees);
      // Copy constructor.
      Fitness(const Fitness& other);

      float get_score()                const;
      float get_score_straightness()   const;

    private:
      Fitness() = delete;

      float score_height;
      float score_straightness;
      float score_organisation;
      float score_coverage;

      void  init_scores();

      float compute_branch_straightness(const std::vector<Vertex>& branch);
      math::Vec3f compute_branch_centroid(const std::vector<Vertex>& branch);

      float compute_score_straightness(const std::vector<std::vector<Vertex>>& branches, int max_strahler);
      float compute_score_organisation(std::vector<std::pair<math::Vec3f, int>> centroids, int max_strahler);
      float compute_score_coverage(std::vector<std::pair<math::Vec3f, int>> centroids);
  };
}

#endif  // FITNESS_H

