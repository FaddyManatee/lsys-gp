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
  Camera::Camera(math::Vec3f position, float sensitivity) {
    this->position    = position;
    this->sensitivity = sensitivity;

    this->speed = 2.0f;
    this->yaw   = 90.0f;
    this->pitch =  0.0f;

    // Camera axes.
    this->front    = { 1.0f, 0.0f, 0.0f };
    this->up       = { 0.0f, 1.0f, 0.0f };
    this->right    = { 0.0f, 0.0f, 1.0f };

    // Initialise both the first_mouse flag and initial mouse position.
    this->first_mouse = true;
    this->last_x = 0.0f;
    this->last_y = 0.0f;
  }

  void Camera::process_input(GLFWwindow *window) {
    // Check if the shift key is pressed to increase speed.
    bool is_shift_held = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT)  == GLFW_PRESS ||
                         glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;

    // Increase the speed if shift is held down, otherwise keep it the same.
    float current_speed = is_shift_held ? this->speed * 4.0f : this->speed;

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

    // Initialise the first mouse movement (to center the cursor).
    if (this->first_mouse) {
      this->last_x = x_pos;
      this->last_y = y_pos;
      this->first_mouse = false;

      // Centre the cursor for the first time.
      glfwSetCursorPos(window, width / 2.0, height / 2.0);
    }

    // Calculate mouse offsets only after the first movement.
    float x_offset = x_pos - this->last_x;
    float y_offset = this->last_y - y_pos;

    this->last_x = x_pos;
    this->last_y = y_pos;

    // Apply sensitivity to the offset.
    x_offset *= this->sensitivity;
    y_offset *= this->sensitivity;

    // Update yaw and pitch based on the offsets.
    this->yaw   += x_offset;
    this->pitch += y_offset;

    // Constrain the pitch to avoid gimbal lock.
    if (this->pitch >  89.0f) this->pitch =  89.0f;
    if (this->pitch < -89.0f) this->pitch = -89.0f;

    // Normalise yaw to be between 0 and 360.
    if (this->yaw > 360.0f) this->yaw -= 360.0f;
    if (this->yaw <   0.0f) this->yaw += 360.0f;

    // Calculate front vector based on yaw and pitch.
    math::Vec3f front;
    front.x = std::cosf(this->yaw   * M_PI / 180.0f) * std::cosf(this->pitch * M_PI / 180.0f);
    front.y = std::sinf(this->pitch * M_PI / 180.0f);
    front.z = std::sinf(this->yaw   * M_PI / 180.0f) * std::cosf(this->pitch * M_PI / 180.0f);

    // Update the front vector.
    this->front = front.normalise();
    /*
     * Recompute the right and up vectors.
     * Right vector should be perpendicular to both the front and up vectors.
     */
    this->right = this->front.cross({0.0f, 1.0f, 0.0f}).normalise();
    /*
     * Recompute the up vector based on the right and front vectors.
     * Up vector should be perpendicular to both the front and right vectors.
     */ 
    this->up = this->right.cross(this->front).normalise();
  }

  void Camera::apply_view() {
    gluLookAt(
      // Eye position
      this->position.x,
      this->position.y,
      this->position.z,
      // Center position (where the camera is looking)
      this->position.x + this->front.x,
      this->position.y + this->front.y,
      this->position.z + this->front.z,
      // Up vector
      this->up.x,
      this->up.y,
      this->up.z
    );
  }
}

