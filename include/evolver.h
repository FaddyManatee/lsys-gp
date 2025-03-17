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
#include "config.h"
#include "tree.h"

namespace genetics {
  struct Generation;

  class Evolver {
    public:
      Evolver(const std::string& path_gen_zero, const std::string& path_config);
      ~Evolver();

      void start(); 
      int DEBUG_visualise();

    private:
      Config *config;
      int     gen_n;

      std::vector<Generation> generations;

      void  compute_average_fitness(Generation& generation);
      void  find_fittest(Generation& generation);
      Tree *host_selection_tournament(const Generation& generation, int tournament_size);
  };
}

#endif  // EVOLVER_H

