/*
 * face.cpp
 *
 * Date: 27/06/2025 19:13
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include "include/face.h"

#define EPSILON 1e-6f

namespace graphics {
  void Face::add_outside_point(int v) {
    this->outside_points.insert(v);
  }

  void Face::flip() {
    std::swap(this->p2, this->p3);
    std::swap(this->v2, this->v3);
  }

  float Face::area() const {
    return 0.5f * (this->p2 - this->p1).cross(this->p3 - this->p1).magnitude();
  }

  float Face::volume(const math::Vec3f& point) const {
    return std::abs((this->p2 - this->p1).cross(this->p3 - this->p1).dot(point - this->p1) / 6.0f);
  }

  // Point-Plane distance.
  float Face::distance(const math::Vec3f& point) const {
    return (point - this->p1).dot(this->normal()); 
  }

  bool Face::can_see(const math::Vec3f& point) const {
    return this->distance(point) > EPSILON;
  }

  math::Vec3f Face::plane_point() const {
    return this->p1;
  }

  math::Vec3f Face::normal() const {
    math::Vec3f n = (this->p2 - this->p1).cross(this->p3 - this->p1);
    return n / n.magnitude();
  }

  int Face::furthest_visible_point(const std::vector<math::Vec3f>& points) const {
    int max_distance   = -1;
    int furthest_point = -1;

    for (const auto& index : this->outside_points) {
      int distance = this->distance(points.at(index));
      
      if (distance > max_distance) {
        max_distance = distance;
        furthest_point = index;
      }
    }
    return furthest_point;
  }

  std::set<int> Face::get_outside_points() const {
    return this->outside_points;
  }

  std::array<int, 3> Face::get_vertex_indices() const {
    return { this->v1, this->v2, this->v3 };
  }

  std::array<math::Vec3f, 3> Face::get_vertices() const {
    return { this->p1, this->p2, this->p3 };
  }

  std::array<Edge, 3> Face::get_edges() const {
    return {
      (this->v1 < this->v2) ? std::make_pair(v1, v2) : std::make_pair(v2, v1),
      (this->v2 < this->v3) ? std::make_pair(v2, v3) : std::make_pair(v3, v2),
      (this->v3 < this->v1) ? std::make_pair(v3, v1) : std::make_pair(v1, v3)
    };
  }

  bool Face::operator==(const Face& other) const {
    return this->v1 == other.v1 && this->v2 == other.v2 && this->v3 == other.v3;
  }
  
  Face::Face(const std::vector<math::Vec3f>& points, int v1, int v2, int v3) {
    // Positional data of each point.
    this->p1 = points.at(v1);
    this->p2 = points.at(v2);
    this->p3 = points.at(v3);

    // Point indices.
    this->v1 = v1;
    this->v2 = v2;
    this->v3 = v3;
  }
}

