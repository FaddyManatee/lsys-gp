/*
 * vec3f.h
 *
 * Date: 10/02/2025 23:00
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef VEC3F_H
#define VEC3F_H

#include <cmath>

namespace math {
  struct Vec3f {
    float x;
    float y;
    float z;

    // Vec3f constructor with default values of 0 (unless specified otherwise).
    inline Vec3f(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}

    // '+' operator overloading for Vec3f addition.
    inline Vec3f operator+(const Vec3f& other) const {
      return Vec3f(x + other.x, y + other.y, z + other.z);
    }

    // '-' operator overloading for Vec3f subtraction.
    inline Vec3f operator-(const Vec3f& other) const {
      return Vec3f(x - other.x, y - other.y, z - other.z);
    }

    // '*' operator overloading for Vec3f scalar multiplication.
    inline Vec3f operator*(float scalar) const {
      return Vec3f(x * scalar, y * scalar, z * scalar);
    }

    // '/' operator overloading for Vec3f scalar division.
    inline Vec3f operator/(float scalar) const {
      if (scalar == 0) { return *this; } // Return original Vec3f vector.
      return Vec3f(x / scalar, y / scalar, z / scalar);
    }

    // Return the unit vector of a Vec3f vector (magnitude of 1 with same direction).
    inline Vec3f normalise() const {
      float sum_squares = x * x + y * y + z * z;
      if (sum_squares == 0) { return *this; }
      return *this / std::sqrt(sum_squares);
    }

    // Return the magnitude of a Vec3f vector.
    inline float magnitude() const {
      float sum_squares = x * x + y * y + z * z;
      return std::sqrt(sum_squares);
    }

    // Dot product of two Vec3f vectors.
    inline float dot(const Vec3f& other) const {
      return x * other.x + y * other.y + z * other.z;
    }

    // Cross product of two Vec3f vectors.
    inline Vec3f cross(const Vec3f& other) const {
      return Vec3f(
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
      );
    }

    inline float distance(const Vec3f& other) const {
      return std::sqrt(
        (other.x - x) * (other.x - x) +
        (other.y - y) * (other.y - y) +
        (other.z - z) * (other.z - z)
      );
    }

    inline static Vec3f zero()   { return Vec3f(0.0f, 0.0f, 0.0f); }
    inline static Vec3f unit_x() { return Vec3f(1.0f, 0.0f, 0.0f); }
    inline static Vec3f unit_y() { return Vec3f(0.0f, 1.0f, 0.0f); }
    inline static Vec3f unit_z() { return Vec3f(0.0f, 0.0f, 1.0f); }
  };
}

#endif  // VEC3F_H

