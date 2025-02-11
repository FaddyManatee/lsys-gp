/*
 * rotation.h
 *
 * Date: 10/02/2025 23:53
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef MAT33_H
#define MAT33_H

#include <cmath>
#include "vec3.h"

namespace turtle {
  struct Mat33f {
    float m[3][3];  // 3x3 matrix.

    // Initialise an identity matrix.
    Mat33f() {
      m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f;
      m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
      m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.1f;
    }

    // '*' operator overloading for Mat33f and Vec3f multiplication.
    Vec3f operator*(const Vec3f& v) const {
      return Vec3f(
        m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
        m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
        m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z
      );
    }

    /* 
     * Returns the rotation matrix around the X-axis.
     * | 1    0       0    |
     * | 0  cos(a) -sin(a) |
     * | 0  sin(a)  cos(a) |
     */ 
    static Mat33f rotateX(float angle) {
      float radians = angle * M_PI / 180.f;
      
      Mat33f m;
      m.m[1][1] =  cos(radians);
      m.m[1][2] = -sin(radians);
      m.m[2][1] =  sin(radians);
      m.m[2][2] =  cos(radians);
      return m;
    }

    /* 
     * Returns the rotation matrix around the Y-axis.
     * |  cos(a)  0  sin(a) |
     * |    0     1    0    | 
     * | -sin(a)  0  cos(a) |
     */ 
    static Mat33f rotateY(float angle) {
      float radians = angle * M_PI / 180.f;

      Mat33f m;
      m.m[0][0] =  cos(radians);
      m.m[0][2] =  sin(radians);
      m.m[2][0] = -sin(radians);
      m.m[2][2] =  cos(radians);
      return m;
    }

    /* 
     * Returns the rotation matrix around the Z-axis.
     * |  cos(a)   sin(a)  0 |
     * | -sin(a)   cos(a)  0 |
     * |    0        0     1 |
     */ 
    static Mat33f rotateZ(float angle) {
      float radians = angle * M_PI / 180.f;

      Mat33f m;
      m.m[0][0] =  cos(radians);
      m.m[0][2] =  sin(radians);
      m.m[2][0] = -sin(radians);
      m.m[2][2] =  cos(radians);
      return m;
    }
  };
}

#endif // MAT33_H

