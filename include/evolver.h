/*
 * evolver.h
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef EVOLVER_H
#define EVOLVER_H

#include <string>
#include <vector>
#include "tree.h"

namespace genetics {
  struct Generation;

  class Evolver {
    public:
      Evolver(const std::string& path, int n_solutions);
      ~Evolver();

      void start(); 
      int DEBUG_visualise();

    private:
      int gen_n;
      int n_solutions;
      std::vector<Generation> generations;

      void  compute_average_fitness(Generation& generation);
      void  find_fittest(Generation& generation);
      Tree *tournament(const Generation& generation, int tournament_size);
  };
}

#endif  // EVOLVER_H

