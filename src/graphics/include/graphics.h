/*
 * graphics.h
 *
 * Date: 25/02/2025 03:05
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "../../genetics/include/tree.h"

namespace graphics {
  enum ViewMode {
    DEFAULT,
    HIGHLIGHTED
  };
  
  int visualise(const genetics::Tree& tree, ViewMode mode = ViewMode::DEFAULT);
}

#endif  // GRAPHICS_H

