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
#include "../../include/graphics.h"
#include "../../include/vec3.h"

#define WIDTH 800
#define HEIGHT 600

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

  /*
   * Set up OpenGL rendering context and settings.
   */
  void setup_opengl() {
    /* Enable depth testing to make sure objects are rendered correctly in 3D.
     *
     * This ensures that the correct objects are drawn in front of others,
     * handling the "depth" or "z-order" of objects in 3D space.
     *
     * Each pixel has a depth value, and the system keeps track of the closest 
     * depth value (the one nearest to the camera) for each pixel already drawn.
     * When a new pixel is about to be drawn, its depth value is compared to the
     * existing depth value at that pixel location:

     * - If the new pixel is closer to the camera (i.e., has a smaller depth value),
     *   it will replace the previous one.
     *
     * - If the new pixel is farther away, it will be discarded.
     */
    glEnable(GL_DEPTH_TEST);

    // Set up the camera perspective (viewing angle, aspect ratio, near/far planes).
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double) WIDTH / HEIGHT, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
  }


  int visualise() {
    // Initialize GLFW and check for errors.
    if (!glfwInit()) {
      return -1;
    }

    // Create a windowed mode window and its OpenGL context.
    GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "OpenGL", NULL, NULL);
  
    // Check if window creation failed.
    if (!window) {
      glfwTerminate();
      return -1;  
    }

    // Set the current context to the created window.
    glfwMakeContextCurrent(window);

    // Enable VSync.
    glfwSwapInterval(1);

    setup_opengl();
    setup_lighting();

    // Main rendering loop.
    while (!glfwWindowShouldClose(window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

      // Reset the view matrix.
      glLoadIdentity();

      // Set up a camera position and look at the scene.
      gluLookAt(
        0.0, 0.0, 5.0,  // Eye position.
        0.0, 0.0, 0.0,  // Look-at position.
        0.0, 1.0, 0.0   // Up vector.
      );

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

