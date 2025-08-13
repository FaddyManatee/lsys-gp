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
  Graphics::Graphics() {
    this->window = nullptr;
    this->quadric = nullptr;

    // Camera setup.
    float sensitivity = 0.1f;
    math::Vec3f position = { 0.0f, 0.0f, -1000.0f };
    this->camera = new Camera(position, sensitivity);
    
    // Settings.
    this->mode = ViewMode::DEFAULT;
    this->hull_enabled = false;
    this->h_key_prev_state = false; 
  }

  Graphics::~Graphics() {
    if (this->quadric) gluDeleteQuadric(this->quadric);
    if (this->window) glfwDestroyWindow(this->window);
    if (this->camera) delete(this->camera);
    glfwTerminate();
  }

  /*
   * Initialise basic lighting (Phong shading) using the OpenGL fixed function
   * pipeline (instead of setting up shaders manually via GLSL).
   */
  void Graphics::setup_lighting() {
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

  void Graphics::framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);

    double aspect = (double) width / height;
  
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 5000.0);
    glMatrixMode(GL_MODELVIEW);
  }

  /*
   * Set up OpenGL rendering context and settings.
   */
  void Graphics::setup_opengl(int width, int height) {
    double aspect = (double) width / height;

    /* Enable depth testing to make sure objects are rendered correctly in 3D.
     *
     * This ensures that the correct objects are drawn in front of others,
     * handling the "depth" or "z-order" of objects in 3D space.
     */
    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, aspect, 0.1, 5000.0);
    glMatrixMode(GL_MODELVIEW);
  }

  math::Vec3f Graphics::hsv_to_rgb(float h, float s, float v) {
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

  math::Vec3f Graphics::colour_from_int(int id) {
    const float golden_angle = 137.508f;
    float hue = std::fmod(id * golden_angle, 360.0f);
    return hsv_to_rgb(hue, 0.8f, 1.0f);
  }

  /*
   * Draw triangle with given colour and opacity.
   */
  void Graphics::draw_triangle(const Face& face, const math::Vec3f& colour, float opacity) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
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
  void Graphics::draw_sphere(float radius, math::Vec3f centre, math::Vec3f colour) {
    glPushMatrix();
    glTranslatef(centre.x, centre.y, centre.z);

    GLfloat material[] = { colour.x, colour.y, colour.z, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, material);

    gluSphere(this->quadric, radius, 5, 5);
    glPopMatrix();
  }

  int Graphics::visualise(const genetics::Tree& tree) {
    this->mode = ViewMode::DEFAULT;

    if (!glfwInit()) return -1;

    this->window = glfwCreateWindow(800, 600, "Tree Visualiser", NULL, NULL);
    if (!this->window) {
      glfwTerminate();
      return -1;
    }

    glfwMakeContextCurrent(this->window);
    glfwSetFramebufferSizeCallback(this->window, framebuffer_size_callback);
    glfwSwapInterval(1);
    glfwSetInputMode(this->window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    setup_opengl(800, 600);
    setup_lighting();

    this->quadric = gluNewQuadric();

    std::vector<math::Vec3f> positions;
    for (const auto& vertex : tree.get_leaves())
      positions.push_back(vertex.get_position());

    auto faces = utils::QuickHull(positions).get_faces();

    // Rendering loop.
    while (!glfwWindowShouldClose(this->window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
      int width, height;
      glfwGetFramebufferSize(this->window, &width, &height);

      // Change view mode.
      if      (glfwGetKey(this->window, GLFW_KEY_1)) this->mode = ViewMode::DEFAULT;
      else if (glfwGetKey(this->window, GLFW_KEY_2)) this->mode = ViewMode::CHANGE;
      else if (glfwGetKey(this->window, GLFW_KEY_3)) this->mode = ViewMode::STRAHLER;
      else if (glfwGetKey(this->window, GLFW_KEY_4)) this->mode = ViewMode::BRANCH;

      // Enable or disable the convex hull.
      bool h_key_curr_state = glfwGetKey(this->window, GLFW_KEY_H) == GLFW_PRESS;
      if (h_key_curr_state && !this->h_key_prev_state) 
        this->hull_enabled = !this->hull_enabled;
      this->h_key_prev_state = h_key_curr_state;

      // Update camera.
      this->camera->process_input(this->window);
      this->camera->mouse_look(this->window, width, height);
      glLoadIdentity();
      this->camera->apply_view();

      math::Vec3f white = { 1.0f, 1.0f, 1.0f };
      math::Vec3f red   = { 1.0f, 0.0f, 0.0f };
      math::Vec3f green = { 0.0f, 1.0f, 0.0f };

      auto branches = tree.get_branches();
      
      // Render the tree branches.
      for (const auto& branch : branches) {
        for (const auto& vertex : branch->get_vertices(false)) {
          math::Vec3f colour = white;

          if (this->mode == ViewMode::CHANGE) {
            switch (branch->get_flag()) {
              case genetics::Flag::CROSSOVER: colour = green; break;
              case genetics::Flag::MUTATION:  colour = red;   break;
              default: colour = white; break;
            }
          }

          float radius = branch->get_strahler();

          if (this->mode == ViewMode::BRANCH)
            colour = colour_from_int(branch->get_id());
          else if (this->mode == ViewMode::STRAHLER)
            colour = colour_from_int(branch->get_strahler() + 2);

          draw_sphere(radius, vertex.get_position(), colour);
        }
      }

      // Render the convex hull if enabled.
      if (this->hull_enabled) {
        for (const auto& face : faces)
          draw_triangle(face, white, 0.5f);
      }

      glfwSwapBuffers(this->window);
      glfwPollEvents();
    }

    return 0;
  }
}

