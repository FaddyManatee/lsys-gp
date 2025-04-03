/*
 * mat33f.h
 *
 * Date: 10/02/2025 23:53
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef MAT33F_H
#define MAT33F_H

#include <cmath>
#include "vec3f.h"

namespace math {
  struct Mat33f {
    float m[3][3];  // 3x3 matrix.

    // Initialise an identity matrix.
    inline Mat33f() {
      m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f;
      m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
      m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f;
    }

    // '*' operator overloading for matrix-matrix multiplication.
    inline Mat33f operator*(const Mat33f& other) const {
      Mat33f result;
      
      for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
          result.m[i][j] = m[i][0] * other.m[0][j] +
                           m[i][1] * other.m[1][j] +
                           m[i][2] * other.m[2][j];
        }
      }
      return result;
    }

    // '*' operator overloading for Mat33f and Vec3f multiplication.
    inline Vec3f operator*(const Vec3f& v) const {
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
    inline static Mat33f rotate_x(float angle) {
      float radians = angle * M_PI / 180.f;
      float cos_angle = std::cos(radians);
      float sin_angle = std::sin(radians);

      Mat33f m;
      m.m[1][1] =  cos_angle;
      m.m[1][2] = -sin_angle;
      m.m[2][1] =  sin_angle;
      m.m[2][2] =  cos_angle;
      return m;
    }

    /* 
     * Returns the rotation matrix around the Y-axis.
     * |  cos(a)  0  sin(a) |
     * |    0     1    0    | 
     * | -sin(a)  0  cos(a) |
     */ 
    inline static Mat33f rotate_y(float angle) {
      float radians = angle * M_PI / 180.f;
      float cos_angle = std::cos(radians);
      float sin_angle = std::sin(radians);

      Mat33f m;
      m.m[0][0] =  cos_angle;
      m.m[0][2] =  sin_angle;
      m.m[2][0] = -sin_angle;
      m.m[2][2] =  cos_angle;
      return m;
    }

    /* 
     * Returns the rotation matrix around the Z-axis.
     * |  cos(a)  -sin(a)  0 |
     * | -sin(a)   cos(a)  0 |
     * |    0        0     1 |
     */ 
    inline static Mat33f rotate_z(float angle) {
      float radians = angle * M_PI / 180.f;
      float cos_angle = std::cos(radians);
      float sin_angle = std::sin(radians);

      Mat33f m;
      m.m[0][0] =  cos_angle;
      m.m[0][1] = -sin_angle;
      m.m[1][0] =  sin_angle;
      m.m[1][1] =  cos_angle;
      return m;
    }
  };
}

#endif // MAT33F_H

