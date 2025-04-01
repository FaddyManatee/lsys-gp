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

  class Fitness {
    public:
      // Construct a Fitness object representing a single tree.
      Fitness(const Tree& tree);
      // Construct a Fitness object representing the average fitness for a collection of trees. 
      Fitness(const std::vector<const Tree *>& trees);
      // Copy constructor.
      Fitness(const Fitness& other);

      float get_score()        const;
      float get_height_score() const;
    
    private:
      float height_score;

      float compute_height_score(const Tree& tree);
  };
}

#endif  // FITNESS_H

