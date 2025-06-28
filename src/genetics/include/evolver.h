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
#include "generation.h"
#include "tree.h"

namespace genetics {
  class Evolver {
    public:
      Evolver(const std::string& path_gen_zero, const std::string& path_config);
      ~Evolver();

      void start();

      int DEBUG_visualise();
      int DEBUG_visualise_fittest();

    private:
      Evolver() = delete;

      Config *config;
      int     gen_n;

      std::vector<const Generation *> generations;

      const Tree *host_selection_tournament();
      const Tree *handle_reproduce();
      const Tree *handle_crossover();
      const Tree *handle_mutation();
  };
}

#endif  // EVOLVER_H

