/*
 * graphics.cpp
 *
 * Date: 24/02/2025 11:42
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>
#include "../../include/graphics.h"

namespace graphics {
  struct Camera {
    math::Vec3f position;
    math::Vec3f front;
    math::Vec3f right;
    math::Vec3f up;

    float speed = 0.1f;
    float sensitivity = 0.1f;
    float yaw = 90.0f;
    float pitch = 0.0f;

    Camera() : position(0.0f, 0.0f, 0.0f), front(0.0f, 0.0f, 1.0f), up(0.0f, 1.0f, 0.0f) {
      // Right vector is perpendicular to front and up.
      right = front.cross(up);
    }

    void process_input(GLFWwindow *window) {
      // Move camera forward (along front vector).
      if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        position = position + front * speed;
  
      // Move camera back (along front vector).
      if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        position = position - front * speed;

      // Move camera left (along right vector).
      if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        position = position - right * speed;

      // Move camera right (along right vector).
      if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        position = position + right * speed;

      // Move camera down (along up vector).
      if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        position = position - up * speed;

      // Move camera up (along up vector).
      if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
        position = position + up * speed;
      }
    }

    void mouse_look(GLFWwindow *window, int width, int height) {
      double x_pos, y_pos;
      glfwGetCursorPos(window, &x_pos, &y_pos);

      // Compute the change in mouse position.
      float x_offset = x_pos - width / 2.0f;
      float y_offset = height / 2.0f - y_pos;

      // Update yaw and pitch based on mouse movement.
      x_offset *= sensitivity;
      y_offset *= sensitivity;

      yaw += x_offset;
      pitch += y_offset;

      // Camera constraints to avoid flipping.
      if (pitch > 89.0f) pitch = 89.0f;
      if (pitch < -89.0f) pitch = -89.0f;
      if (yaw > 360.0f) yaw -= 360.0f;
      if (yaw < 0.0f) yaw += 360.0f;

      // Update the front vector based on the updated angles.
      math::Vec3f front;
      front.x = std::cosf(yaw * M_PI / 180.f) * std::cosf(pitch * M_PI / 180.f);
      front.y = std::sinf(pitch * M_PI / 180.f);
      front.z = std::sinf(yaw * M_PI / 180.f) * std::cosf(pitch * M_PI / 180.f);
      this->front = front.normalise();

      // Recalculate right and up vectors.
      right = this->front.cross(up).normalise();
      up = right.cross(this->front).normalise();

      // Reset the cursor to the center of the screen
      glfwSetCursorPos(window, width / 2.0f, height / 2.0f);
    }

    void apply_view() {
      gluLookAt(
        position.x, position.y, position.z,                                // Eye position.
        position.x + front.x, position.y + front.y, position.z + front.z,  // Look-at position.
        up.x, up.y, up.z                                                   // Up vector.
      );
    }
  };

  /*
   * Initialise basic lighting (Phong shading) using the OpenGL fixed function
   * pipeline (instead of setting up shaders manually via GLSL).
   */
  void setup_lighting() {
    GLfloat ambient_light[]  = { 0.2f, 0.2f, 0.2f, 1.0f };  // Low ambient light.
    GLfloat diffuse_light[]  = { 1.0f, 1.0f, 1.0f, 1.0f };  // White diffuse light.
    GLfloat specular_light[] = { 1.0f, 1.0f, 1.0f, 1.0f };  // White specular light.
    GLfloat light_position[] = { 1.0f, 1.0f, 1.0f, 0.0f };

    // Enable lighting for a single light source.
    glEnable(GL_LIGHTING);   
    glEnable(GL_LIGHT0);
    
    // Set light properties for the light source.
    glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient_light);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specular_light);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
  
    glDisable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_DIFFUSE);
  }

  /*
   * Set up OpenGL rendering context and settings.
   */
  void setup_opengl(int width, int height) {
    /* Enable depth testing to make sure objects are rendered correctly in 3D.
     *
     * This ensures that the correct objects are drawn in front of others,
     * handling the "depth" or "z-order" of objects in 3D space.
     *
     * - If the new pixel is closer to the camera (i.e., has a smaller depth value),
     *   it will replace the previous one.
     *
     * - If the new pixel is farther away, it will be discarded.
     */
    glEnable(GL_DEPTH_TEST);

    // Set up the camera perspective (viewing angle, aspect ratio, near/far planes).
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double) width / height, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
  }

  /*
   * Draw a sphere in 3D space given a radius and centre point.
   */
  void draw_sphere(float radius, math::Vec3f centre, math::Vec3f colour) {
    GLUquadric *quadric = gluNewQuadric();

    // Save the current transformation matrix.
    glPushMatrix();

    // Translate to the centre of the sphere.
    glTranslatef(centre.x, centre.y, centre.z);

    GLfloat material[] = { colour.x, colour.y, colour.z, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material);

    /*
     * The last two parameters (stacks and slices) determine the level of
     * detail for the sphere.
     */
    gluSphere(quadric, radius, 40, 40);

    // Restore the previous transformation matrix.
    glPopMatrix();

    gluDeleteQuadric(quadric);
  }

  /*
   * Draw lines in 3D space using pairs of vertices.
   */
  void draw_line(float width, math::Vec3f start, math::Vec3f end, math::Vec3f colour) {
    glDisable(GL_LIGHTING);

    glColor3f(colour.x, colour.y, colour.z);
    glLineWidth(width);  

    glBegin(GL_LINES);
      glVertex3f(start.x, start.y, start.z);
      glVertex3f(end.x, end.y, end.z);
    glEnd();

    glEnable(GL_LIGHTING);
  }

  int visualise(int width, int height) {
    // Initialize GLFW and check for errors.
    if (!glfwInit()) {
      return -1;
    }

    // Create a windowed mode window and its OpenGL context.
    GLFWwindow *window = glfwCreateWindow(width, height, "OpenGL", NULL, NULL);
  
    // Check if window creation failed.
    if (!window) {
      glfwTerminate();
      return -1;  
    }

    // Set the current context to the created window.
    glfwMakeContextCurrent(window);

    // Enable VSync.
    glfwSwapInterval(1);

    setup_opengl(width, height);
    setup_lighting(); 
    
    Camera camera;
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Main rendering loop.
    while (!glfwWindowShouldClose(window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
      // Process user input (mouse and keyboard).
      camera.process_input(window);
      camera.mouse_look(window, width, height);

      // Reset the view matrix.
      glLoadIdentity();

      // Apply the camera view using gluLookat().
      camera.apply_view();

      math::Vec3f centre1, centre2, centre3;
      math::Vec3f colour;
      float radius = 1.0f;

      centre1 = { -1.0f,  0.0f,   0.0f };
      centre2 = {  1.0f,  3.0f, -10.0f };
      centre3 = {  3.0f,  0.6f,  -3.0f };

      colour = {  1.0f, 0.0f, 0.0f };  // Red diffuse colour.
      draw_sphere(radius, centre1, colour);

      colour = {  0.0f, 1.0f, 0.0f };  // Green diffuse colour.
      draw_sphere(radius, centre2, colour);

      colour = { 0.0f, 0.0f, 1.0f };  // Blue diffuse colour.
      draw_sphere(radius, centre3, colour);

      math::Vec3f start_point;
      math::Vec3f end_point;
      float width = 2.0f;
      colour = { 1.0f, 0.0f, 1.0f };  // Magenta colour.

      draw_line(width, centre1, centre2, colour);
      draw_line(width, centre2, centre3, colour);

      // Swap the front and back buffers.
      glfwSwapBuffers(window);

      // Poll for events (e.g. input and window resizing).
      glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
  }
}

