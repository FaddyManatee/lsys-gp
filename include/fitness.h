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

namespace genetics {
  class Tree;

  class Fitness {
    public:
      Fitness(Tree *tree);

      float get_score()        const;
      float get_height_score() const;
    
    private:
      float height_score;

      void compute_height_score(Tree *tree);
  };
}

#endif  // FITNESS_H

