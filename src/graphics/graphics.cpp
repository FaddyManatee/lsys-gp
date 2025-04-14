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

namespace graphics {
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

  void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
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

  int visualise(const genetics::Tree& tree, ViewMode mode) {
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

    // Main rendering loop.
    while (!glfwWindowShouldClose(window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
      int width, height;
      glfwGetFramebufferSize(window, &width, &height);
      
      // Process user input (mouse and keyboard).
      camera.process_input(window);
      camera.mouse_look(window, width, height);

      // Reset the view matrix.
      glLoadIdentity();

      // Apply the camera view.
      camera.apply_view();

      // Diffuse colours.
      math::Vec3f cyan    = { 0.0f, 1.0f, 1.0f };
      math::Vec3f magenta = { 1.0f, 0.0f, 1.0f };
      math::Vec3f yellow  = { 1.0f, 1.0f, 0.0f };

     auto branch_vertices = tree.get_branch_vertices(); 

      for (const auto& branch : branch_vertices) {
        for (const auto& vertex : branch) {
          math::Vec3f colour = yellow;

          if (mode == ViewMode::HIGHLIGHTED) {
            switch (vertex.flag) {
              case genetics::VertexFlag::CROSSOVER:
                colour = cyan;
                break;
          
              case genetics::VertexFlag::MUTATION:
                colour = yellow;
                break;

              default:
                colour = magenta;
                break;
            }
          }
          // Visualise the vertex.
          draw_sphere(std::log(vertex.weight) + 1, vertex.position, colour, quadric);
        }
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

