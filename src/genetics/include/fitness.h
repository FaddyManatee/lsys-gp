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

#include <vector>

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

      void  init_scores();
      float get_score()              const;
      float get_height_score()       const;
      float get_spread_score()       const;
      float get_cohesion_score()     const;
      float get_straightness_score() const;

      float get_separation_score(float spread_weight, float cohesion_weight) const; 
    
    private:
      float height;
      float spread;
      float cohesion;
      float straightness;

      void  compute_separation_scores(const Tree& tree);
      float compute_branch_straightness(const std::vector<Vertex>& branch);
  };
}

#endif  // FITNESS_H

