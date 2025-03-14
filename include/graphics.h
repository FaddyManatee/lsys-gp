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
#include "tree.h"
#include "vec3.h"

namespace graphics {
  int visualise(std::vector<genetics::Vertex> vertices, int width, int height);
}

#endif  // GRAPHICS_H

