/*
 * turtle.cpp
 *
 * Date: 10/02/2025 14:58
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef TURTLE_H
#define TURTLE_H

#include <string>

#include "symbols.h"


namespace turtle {
  class Turtle {
    public:
      Turtle(const std::string& instructions,
             float angle,
             float angle_d,
             float length,
             float length_d
      );
      ~Turtle();

      void draw();
  
    private:
      std::string instructions;
      float angle;
      float angle_d;
      float length;
      float length_d;
  };
}
#endif  // TURTLE_H
