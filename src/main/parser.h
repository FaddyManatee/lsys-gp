/*
 * parser.h
 *
 * Date: 10/02/2025 16:36
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef PARSER_H
#define PARSER_H

#include <string>

namespace parser {
  struct Result {
    float angle;
    float angle_d;
    float length;
    float length_d;
    std::string string;
  };

  Result parse(std::string string);
}

#endif  // PARSER_H

