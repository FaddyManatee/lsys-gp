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

#include <vector>

#include "../../genetics/include/tree.h"

namespace graphics {
  enum ViewMode {
    NORMAL,
    HIGHLIGHTED
  };
  
  int visualise(const std::vector<genetics::Vertex>& vertices, ViewMode mode = ViewMode::NORMAL);
}

#endif  // GRAPHICS_H

