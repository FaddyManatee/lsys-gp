/*
 * graphics.cpp
 *
 * Date: 24/02/2025 11:42
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cmath>

#include <GL/gl.h>
#include <GL/glu.h>
#include <GLFW/glfw3.h>

#include "include/camera.h"
#include "include/graphics.h"
#include "../utils/include/quickhull.h"

namespace graphics {
  enum ViewMode {
    DEFAULT,
    CHANGE,
    STRAHLER,
    BRANCH
  };

  /*
   * Initialise basic lighting (Phong shading) using the OpenGL fixed function
   * pipeline (instead of setting up shaders manually via GLSL).
   */
  void setup_lighting() {
    GLfloat ambient_light[]  = { 0.5f, 0.5f, 0.5f, 1.0f };  // Low ambient light.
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

  void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);

    double aspect = (double) width / height;
  
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(
      45.0,    // Field-of-view (FOV).
      aspect,  // Aspect ratio.
      0.1,     // Near plane.
      5000.0   // Far plane.
    );
    glMatrixMode(GL_MODELVIEW);
  }

  /*
   * Set up OpenGL rendering context and settings.
   */
  void setup_opengl(int width, int height) {
    double aspect = (double) width / height;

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

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(
      45.0,    // Field-of-view (FOV).
      aspect,  // Aspect ratio.
      0.1,     // Near plane.
      5000.0   // Far plane.
    );
    glMatrixMode(GL_MODELVIEW);
  }

  math::Vec3f hsv_to_rgb(float h, float s, float v) {
    float c = v * s;
    float x = c * (1 - std::fabs(fmod(h / 60.0f, 2) - 1));
    float m = v - c;
    float r, g, b;

    if      (h <  60) { r = c; g = x; b = 0; }
    else if (h < 120) { r = x; g = c; b = 0; }
    else if (h < 180) { r = 0; g = c; b = x; }
    else if (h < 240) { r = 0; g = x; b = c; }
    else if (h < 300) { r = x; g = 0; b = c; }
    else              { r = c; g = 0; b = x; }

    return math::Vec3f(r + m, g + m, b + m);
  }

  math::Vec3f colour_from_int(int id) {
    const float golden_angle = 137.508f;
    float hue = std::fmod(id * golden_angle, 360.0f);
    return hsv_to_rgb(hue, 0.8f, 1.0f);
  }

  /*
   * Draw triangle with given colour and opacity.
   */
  void draw_triangle(const Face& face, const math::Vec3f& colour, float opacity) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Optional: disable depth writing to avoid occlusion artifacts.
    glDepthMask(GL_FALSE);

    GLfloat material[] = { colour.x, colour.y, colour.z, opacity };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material);

    auto vertices = face.get_vertices();

    glBegin(GL_TRIANGLES);
      glVertex3f(vertices.at(0).x, vertices.at(0).y, vertices.at(0).z);
      glVertex3f(vertices.at(1).x, vertices.at(1).y, vertices.at(1).z);
      glVertex3f(vertices.at(2).x, vertices.at(2).y, vertices.at(2).z);
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
  }

  /*
   * Draw a sphere in 3D space given a radius and centre point.
   */
  void draw_sphere(float radius, math::Vec3f centre, math::Vec3f colour, GLUquadric *quadric) {
    // Save the current transformation matrix.
    glPushMatrix();

    // Translate to the centre of the sphere.
    glTranslatef(centre.x, centre.y, centre.z);

    GLfloat material[] = { colour.x, colour.y, colour.z, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material);

    /*
     * The last two parameters (stacks and slices) determine the level of
     * detail.
     */
    gluSphere(quadric, radius, 5, 5);

    // Restore the previous transformation matrix.
    glPopMatrix();
  }

  int visualise(const genetics::Tree& tree) {
    auto mode = ViewMode::DEFAULT;

    // Initialise GLFW and check for errors.
    if (!glfwInit()) {
      return -1;
    }

    // Create a windowed mode window and its OpenGL context (default size).
    GLFWwindow *window = glfwCreateWindow(800, 600, "Tree Visualiser", NULL, NULL);
  
    // Check if window creation failed.
    if (!window) {
      glfwTerminate();
      return -1;  
    }

    // Set the current context to the created window.
    glfwMakeContextCurrent(window);

    // Register the framebuffer size callback to handle dynamic window resizing.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Enable VSync.
    glfwSwapInterval(1);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // Apply OpenGL settings and setup lighting.
    setup_opengl(800, 600);
    setup_lighting(); 

    // Camera with inital position.
    Camera camera({ 0.0f, 0.0f, -1000.0f }, 0.1f);

    // Initialise the quadric object for sphere drawing.
    GLUquadric *quadric = gluNewQuadric();

    std::vector<math::Vec3f> positions;
    for (const auto& vertex : tree.get_leaves())
      positions.push_back(vertex.get_position());

    auto faces = utils::QuickHull(positions).get_faces();

    bool hull_enabled = false;
    bool h_key_prev_state = false;

    // Main rendering loop.
    while (!glfwWindowShouldClose(window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
      int width, height;
      glfwGetFramebufferSize(window, &width, &height);

      // Select view mode.
      if (glfwGetKey(window, GLFW_KEY_1))
        mode = ViewMode::DEFAULT;
      else if (glfwGetKey(window, GLFW_KEY_2))
        mode = ViewMode::CHANGE;
      else if (glfwGetKey(window, GLFW_KEY_3))
        mode = ViewMode::STRAHLER;
      else if (glfwGetKey(window, GLFW_KEY_4))
        mode = ViewMode::BRANCH;

      bool h_key_curr_state = glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS;

      if (h_key_curr_state && !h_key_prev_state)
        hull_enabled = !hull_enabled;

      h_key_prev_state = h_key_curr_state;      
      
      // Process user input (mouse and keyboard).
      camera.process_input(window);
      camera.mouse_look(window, width, height);

      // Reset the view matrix.
      glLoadIdentity();

      // Apply the camera view.
      camera.apply_view();

      // Diffuse colours.
      math::Vec3f white = { 1.0f, 1.0f, 1.0f };
      math::Vec3f red   = { 1.0f, 0.0f, 0.0f };
      math::Vec3f green = { 0.0f, 1.0f, 0.0f };

      auto branches = tree.get_branches();
      
      for (const auto& branch : branches) {
        for (const auto& vertex : branch->get_vertices(false)) {
          math::Vec3f colour = white;

          if (mode == ViewMode::CHANGE) {
            switch (branch->get_flag()) {
              case genetics::Flag::CROSSOVER:
                colour = green;
                break;
          
              case genetics::Flag::MUTATION:
                colour = red;
                break;

              default:
                colour = white;
                break;
            }
          }

          float radius = branch->get_strahler();

          if (mode == ViewMode::BRANCH)
            colour = colour_from_int(branch->get_id());
          else if (mode == ViewMode::STRAHLER)
            colour = colour_from_int(branch->get_strahler() + 2);
          draw_sphere(radius, vertex.get_position(), colour, quadric);
        }
      }

      if (hull_enabled) {
        for (const auto& face : faces)
          draw_triangle(face, white, 0.5f);
      }

      // Swap the front and back buffers.
      glfwSwapBuffers(window);

      // Poll for events (e.g. input and window resizing).
      glfwPollEvents();
    }

    gluDeleteQuadric(quadric);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
  }
}

