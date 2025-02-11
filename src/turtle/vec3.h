/*
 * vec3.h
 *
 * Date: 10/02/2025 23:00
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef VEC3_H
#define VEC3_H

#include <cmath>

namespace turtle {
  struct Vec3f {
    float x;
    float y;
    float z;

    // Vec3f constructor with default values of 0 (unless specified otherwise).
    Vec3f(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}

    // '+' operator overloading for Vec3f addition.
    Vec3f operator+(const Vec3f& other) const {
      return Vec3f(x + other.x, y + other.y, z + other.z);
    }

    // '-' operator overloading for Vec3f subtraction.
    Vec3f operator-(const Vec3f& other) const {
      return Vec3f(x - other.x, y - other.y, z - other.z);
    }

    // '*' operator overloading for Vec3f scalar multiplication.
    Vec3f operator*(float scalar) const {
      return Vec3f(x * scalar, y * scalar, z * scalar);
    }

    // '/' operator overloading for Vec3f scalar division.
    Vec3f operator/(float scalar) const {
      if (scalar == 0) { return *this;  // Return original Vec3f vector. }
      return Vec3f(x / scalar, y / scalar, z / scalar);
    }

    // Convert a Vec3f vector to a unit vector (magnitude of 1 with same direction).
    Vec3f normalise() const {
      float sum_squares = x * x + y * y + z * z;
      if (sum_squares == 0) { return *this; }
      return *this / std::sqrt(sum_squares);
    }

    // Dot product of two Vec3f vectors.
    float dot(const Vec3f& other) {
      return x * other.x + y * other.y + z * other.z;
    }

    // Cross product of two Vec3f vectors.
    Vec3f cross(const Vec3f& other) {
      return Vec3f(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
      );
    }

    const Vec3f ZERO(0.0f, 0.0f, 0.0f);    // Zero vector.
    const Vec3f UNIT_X(1.0f, 0.0f, 0.0f);  // Unit vector (x-axis).
    const Vec3f UNIT_Y(0.0f, 1.0f, 0.0f);  // Unit vector (y-axis).
    const Vec3f UNIT_Z(0.0f, 0.0f, 1.0f);  // Unit vector (z-axis).
  };
}

#endif  // VEC3_H
