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

#include <GL/glu.h>
#include <GLFW/glfw3.h>

#include "camera.h"
#include "../../genetics/include/tree.h"
#include "../../utils/include/quickhull.h"

namespace graphics {
  class Graphics {
    public:
      Graphics();
      ~Graphics();
    
      int visualise(const genetics::Tree& tree);

    private:
      enum ViewMode {
        DEFAULT,
        CHANGE,
        STRAHLER,
        BRANCH
      };

      GLFWwindow *window;
      GLUquadric *quadric;
      Camera     *camera;

      ViewMode mode;
      bool     hull_enabled;
      bool     h_key_prev_state;

      static void framebuffer_size_callback(GLFWwindow *window, int width, int height);

      void setup_lighting();
      void setup_opengl(int width, int height);
      void draw_triangle(const Face& face, const math::Vec3f& colour, float opacity);
      void draw_sphere(float radius, math::Vec3f centre, math::Vec3f colour);
      math::Vec3f hsv_to_rgb(float h, float s, float v);
      math::Vec3f colour_from_int(int id);
  };
}

#endif  // GRAPHICS_H

