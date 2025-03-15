/*
 * evolve.h
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef EVOLVE_H
#define EVOLVE_H

#include <string>
#include <vector>
#include "tree.h"

namespace genetics {
  struct Generation;

  class Evolve {
    public:
      Evolve(const std::string& path);
      ~Evolve();

      void start(); 
      int DEBUG_visualise();

    private:
      int gen_n;
      std::vector<Generation> generations;
  };
}

#endif  // EVOLVE_H

