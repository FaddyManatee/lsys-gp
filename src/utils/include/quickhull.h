/*
 * quickhull.h
 *
 * Date: 27/06/2025 19:13
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef QUICKHULL_H
#define QUICKHULL_H

#include <vector>

#include "../../graphics/include/face.h"

namespace utils { 
  class QuickHull {
    public:
      QuickHull(const std::vector<math::Vec3f>& points);

      int   n_points_on_hull()                const;
      int   n_points_in_hull()                const;
      float get_volume()                      const;
      float get_surface_area()                const;

      std::vector<graphics::Face> get_faces() const;

    private:
      QuickHull() = delete;

      float surface_area;
      float volume;

      std::vector<graphics::Face> faces;
      std::vector<math::Vec3f>    points;
      std::set<int>               points_on_hull;
      std::vector<int>            indices;
      std::vector<int>            tetra_indices;
      math::Vec3f                 tetra_centroid;

      void compute_initial_tetrahedron();
      void build_initial_hull();
      std::vector<graphics::Face> visible_faces(
        const math::Vec3f& point,
        const std::vector<graphics::Face>& faces
      );
  };
}

#endif  // QUICKHULL_H

