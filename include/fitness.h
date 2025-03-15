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

#include "tree.h"

namespace genetics {
  // Static class for evaluating the fitness of trees.
  class Fitness {
    public:
      static float evaluate_fitness(Tree *tree);
    
    private:
      Fitness();

      static float height_score(Tree *tree);
  };
}

#endif  // FITNESS_H

