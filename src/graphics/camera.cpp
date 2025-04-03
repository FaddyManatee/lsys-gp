/*
 * camera.cpp
 *
 * Date: 31/03/2025 18:25
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cmath>

#include <GL/glu.h>
#include <GLFW/glfw3.h>

#include "include/camera.h"

namespace graphics {
  Camera::Camera(float sensitivity) : sensitivity(sensitivity) {
    this->speed = 2.0f;
    this->yaw   = 0.0f;
    this->pitch = 0.0f;

    // Initial camera position.
    this->position = { 0.0f, 120.0f, -400.0f };

    // Camera axes.
    this->front    = { 0.0f, 0.0f, 1.0f };
    this->up       = { 0.0f, 1.0f, 0.0f };
    this->right    = this->front.cross(this->up);
  }

  void Camera::process_input(GLFWwindow *window) {
    // Check if the shift key is pressed to increase speed.
    bool is_shift_held = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT)  == GLFW_PRESS ||
                         glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;

    // Increase the speed if shift is held down, otherwise keep it the same.
    float current_speed = is_shift_held ? this->speed * 6.0f : this->speed;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
      this->position = this->position + this->front * current_speed;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
      this->position = this->position - this->front * current_speed;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
      this->position = this->position - this->right * current_speed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
      this->position = this->position + this->right * current_speed;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
      this->position = this->position - this->up * current_speed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
      this->position = this->position + this->up * current_speed;
  }

  void Camera::mouse_look(GLFWwindow *window, int width, int height) {
    double x_pos, y_pos;
    glfwGetCursorPos(window, &x_pos, &y_pos);

    float x_offset = x_pos - width / 2.0f;
    float y_offset = height / 2.0f - y_pos;

    x_offset *= this->sensitivity;
    y_offset *= this->sensitivity;

    this->yaw += x_offset;
    this->pitch += y_offset;

    if (this->pitch >  89.0f) this->pitch =  89.0f;
    if (this->pitch < -89.0f) this->pitch = -89.0f;
    if (this->yaw   > 360.0f) this->yaw  -= 360.0f;
    if (this->yaw   <   0.0f) this->yaw  += 360.0f;

    math::Vec3f front;
    front.x = std::cosf(this->yaw   * M_PI / 180.0f) * std::cosf(this->pitch * M_PI / 180.0f);
    front.y = std::sinf(this->pitch * M_PI / 180.0f);
    front.z = std::sinf(this->yaw   * M_PI / 180.0f) * std::cosf(this->pitch * M_PI / 180.0f);

    this->front = front.normalise();
    this->right = this->front.cross(this->up).normalise();
    this->up    = this->right.cross(this->front).normalise();

    glfwSetCursorPos(window, width / 2.0, height / 2.0);
  }

  void Camera::apply_view() {
    gluLookAt(
      // Eye.
      this->position.x,
      this->position.y,
      this->position.z,
      // Centre.
      this->position.x + this->front.x,
      this->position.y + this->front.y,
      this->position.z + this->front.z,
      // Up.
      this->up.x,
      this->up.y,
      this->up.z
    );
  }
}

