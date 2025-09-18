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
      void save_results(const std::string& path_results);
      int visualise_fittest();

    private:
      Evolver() = delete;

      Config *config;
      int     generation_n;

      std::vector<const Generation *> generations;

      const Tree *host_selection_tournament(int generation);
      const Tree *handle_reproduce(int generation);
      const Tree *handle_crossover(int generation);
      const Tree *handle_mutation(int generation);
  };
}

#endif  // EVOLVER_H

