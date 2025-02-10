/*
 * turtle.cpp
 *
 * Date: 10/02/2025 14:58
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include "turtle.h"


namespace turtle { 
  Turtle::Turtle(const std::string& instructions,
                 float angle, float angle_d,
                 float length, float length_d)
  {
      this->instructions = instructions;
      this->angle = angle;
      this->angle_d = angle_d;
      this->length_d = length_d;
  }
}
