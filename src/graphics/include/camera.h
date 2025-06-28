/*
 * camera.h
 *
 * Date: 31/03/2025 18:25
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef CAMERA_H
#define CAMERA_H

#include <cmath>

#include <GLFW/glfw3.h>

#include "../../math/vec3f.h"

namespace graphics {
  class Camera {
    public:
      Camera(math::Vec3f position, float sensitivity);

      void process_input(GLFWwindow *window);
      void mouse_look(GLFWwindow *window, int width, int height);
      void apply_view();

    private:
      Camera() = delete;
      
      math::Vec3f position;
      math::Vec3f front;
      math::Vec3f right;
      math::Vec3f up;

      float speed;
      float sensitivity;
      float yaw;
      float pitch;

      bool  first_mouse;
      float last_x;
      float last_y;
  };
}

#endif  // CAMERA_H

