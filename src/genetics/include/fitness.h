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

#include <string>
#include <utility>
#include <vector>
#include "../../math/vec3f.h"

namespace genetics {
  class Vertex;
  class Branch;
  class Tree;

  class Fitness {
    public:
      // Construct a Fitness object representing a single tree.
      Fitness(const Tree& tree);
      // Construct a Fitness object representing the average fitness scores for a collection of trees. 
      Fitness(const std::vector<const Tree*>& trees);
      // Copy constructor.
      Fitness(const Fitness& other);

      std::string to_string() const;

      double get_score()                     const;
      double get_score_branch_height()       const;
      double get_score_branch_straightness() const;
      double get_score_branch_organisation() const;
      double get_score_weight_distribution() const;
      double get_score_crown_coverage()      const;
      double get_score_crown_volume()        const;
      double get_score_crown_isotropy()      const;
      double get_score_strahler()            const;
      double get_score_bifurcation()         const;
      double get_score_width_height()        const;
      double get_score_widht_height()        const;

    private:
      Fitness() = delete;

      double score_branch_height;
      double score_branch_straightness;
      double score_branch_organisation;
      double score_weight_distribution;
      double score_crown_coverage;
      double score_crown_volume;
      double score_crown_isotropy;
      double score_strahler;
      double score_bifurcation;
      double score_width_height;

      void  init_scores();

      double closeness(double actual, double target, double k);

      void compute_score_branch_straightness(
        const std::vector<const Branch*>& branches,
        int max_strahler
      );

      void compute_score_branch_organisation(
        const std::vector<std::pair<math::Vec3f, int>>& points,
        int max_strahler
      );

      void compute_score_weight_distribution(
        const std::vector<const Branch*>& branches,
        float max_weight
      );

      void compute_scores_crown(const std::vector<Vertex>& leaves);
  };
}

#endif  // FITNESS_H

