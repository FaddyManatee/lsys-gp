/*
 * face.h
 *
 * Date: 27/06/2025 19:13
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef FACE_H
#define FACE_H

#include <array>
#include <set>
#include <utility>
#include <vector>

#include "../../math/vec3f.h"

namespace graphics {
  using Edge = std::pair<int, int>;

  class Face {
    public:
      Face(const std::vector<math::Vec3f>& points, int v1, int v2, int v3);

      bool operator==(const Face& other)                                       const;

      math::Vec3f plane_point()                                                const;
      math::Vec3f normal()                                                     const;

      float area()                                                             const;
      float volume(const math::Vec3f& point)                                   const;
      float distance(const math::Vec3f& point)                                 const;
      bool  can_see(const math::Vec3f& point)                                  const;
      int   furthest_visible_point(const std::vector<math::Vec3f>& points)     const;

      std::array<int, 3>         get_vertex_indices()                          const;
      std::array<Edge, 3>        get_edges()                                   const;
      std::array<math::Vec3f, 3> get_vertices()                                const;
      std::set<int> get_outside_points()                                       const;

      void add_outside_point(int v);
      void flip();

    private:
      Face() = delete;
      
      int           v1;
      int           v2;
      int           v3;
      math::Vec3f   p1;
      math::Vec3f   p2;
      math::Vec3f   p3;
      std::set<int> outside_points;
  };
}

#endif  // FACE_H

