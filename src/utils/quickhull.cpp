/*
 * quickhull.cpp
 *
 * Date: 27/06/2025 19:13
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <limits>
#include <map>

#include "include/quickhull.h"

namespace utils {
  void QuickHull::compute_initial_tetrahedron() {
    // Find extreme points on the x-axis.
    auto min_x_it = std::min_element(this->points.begin(), this->points.end(),
      [](const math::Vec3f& a, const math::Vec3f& b) {
        return a.x < b.x; 
      });

    auto max_x_it = std::max_element(this->points.begin(), this->points.end(),
      [](const math::Vec3f& a, const math::Vec3f& b) {
        return a.x < b.x; 
      });

    int min_x_index = std::distance(this->points.begin(), min_x_it);
    int max_x_index = std::distance(this->points.begin(), max_x_it);

    // Find point farthest from the line between min_x and max_x.
    math::Vec3f line_vector = *max_x_it - *min_x_it;
    line_vector = line_vector / line_vector.magnitude();
    
    std::vector<float> distances;

    for (const auto& index : this->indices) {
      if (index == min_x_index || index == max_x_index) {
        distances.push_back(-1.0f);
        continue;
      }

      math::Vec3f vector     = this->points.at(index) - this->points.at(min_x_index);
      math::Vec3f projection = line_vector * vector.dot(line_vector);

      float distance = (vector - projection).magnitude();
      distances.push_back(distance);
    }

    auto max_dist_it    = std::max_element(distances.begin(), distances.end());
    int  max_dist_index = std::distance(distances.begin(), max_dist_it); 

    // Find point farthest from the plane defined by the above three points.
    graphics::Face face(this->points, min_x_index, max_x_index, max_dist_index);
    distances.clear();

    for (const auto& index : this->indices) {
      if (index == min_x_index || index == max_x_index || index == max_dist_index) {
        distances.push_back(-1.0f);
        continue;
      }

      float distance = std::abs(face.distance(this->points.at(index)));
      distances.push_back(distance);
    }

    auto max_dist_plane_it    = std::max_element(distances.begin(), distances.end());
    int  max_dist_plane_index = std::distance(distances.begin(), max_dist_plane_it); 

    this->tetra_indices.push_back(min_x_index);
    this->tetra_indices.push_back(max_x_index);
    this->tetra_indices.push_back(max_dist_index);
    this->tetra_indices.push_back(max_dist_plane_index);
  }

  void QuickHull::build_initial_hull() {
    auto tetra = this->tetra_indices;

    // Faces of the initial tetrahedron.
    this->faces.push_back(graphics::Face(this->points, tetra.at(0), tetra.at(1), tetra.at(2)));
    this->faces.push_back(graphics::Face(this->points, tetra.at(0), tetra.at(1), tetra.at(3)));
    this->faces.push_back(graphics::Face(this->points, tetra.at(0), tetra.at(2), tetra.at(3)));
    this->faces.push_back(graphics::Face(this->points, tetra.at(1), tetra.at(2), tetra.at(3)));

    // Ensure all normals point outwards.
    for (const auto& index : tetra)
      this->tetra_centroid = this->tetra_centroid + this->points.at(index);
    this->tetra_centroid = this->tetra_centroid / tetra.size();

    for (auto& face : this->faces) {
      if (face.distance(this->tetra_centroid) > 0)
        face.flip();
    }

    // Assign points outside hull faces.
    for (const auto& index : this->indices) {
      if (std::find(tetra.begin(), tetra.end(), index) != tetra.end())
        continue;

      for (auto& face : this->faces) {
        if (face.can_see(this->points.at(index))) {
          face.add_outside_point(index);
          break;
        }
      }
    }
  }

  std::vector<graphics::Face> QuickHull::visible_faces(
    const math::Vec3f& point,
    const std::vector<graphics::Face>& faces
  ) {

    std::vector<graphics::Face> visible;
    
    for (const auto& face : faces) {
      if (face.can_see(point))
        visible.push_back(face);
    }
    return visible;
  }

  int QuickHull::n_points_on_hull() const {
    return this->points_on_hull.size();
  }

  int QuickHull::n_points_in_hull() const {
    return this->points.size() - this->points_on_hull.size();
  }

  float QuickHull::get_surface_area() const {
    return (std::isnan(this->surface_area) || this->surface_area <= 0.0f)
        ? std::numeric_limits<float>::quiet_NaN()
        : this->surface_area;
  }

  float QuickHull::get_volume() const {
    return (std::isnan(this->volume) || this->volume <= 0.0f)
        ? std::numeric_limits<float>::quiet_NaN()
        : this->volume;
  }

  std::vector<graphics::Face> QuickHull::get_faces() const {
    return this->faces;
  }

  QuickHull::QuickHull(const std::vector<math::Vec3f>& points) {
    this->points       = points;
    this->surface_area = 0.0f;
    this->volume       = 0.0f;

    for (std::size_t i = 0; i < points.size(); ++i)
      this->indices.push_back(i);

    this->compute_initial_tetrahedron();
    this->build_initial_hull();

    while (true) {
      // Pick a face with outside points.
      graphics::Face *face = nullptr;

      for (auto& f : faces) {
        if (f.get_outside_points().size() > 0) {
          face = &f;
          break;
        }
      }

      if (face == nullptr)
        // No more points outside the hull. Finished!
        break;

      // Get the furthest point visible by the face.
      int  furthest_point_index = face->furthest_visible_point(points);
      auto furthest_point = points.at(furthest_point_index);

      // Find all faces visible to this point.
      auto visible = visible_faces(furthest_point, this->faces);

      /* 
       * Find horizon edges (connect visible and non-visible faces).
       *
       * For each edge of each visible face, if the adjacent face is non-visible,
       * then that edge is a horizon edge.
       */
      std::vector<graphics::Edge> horizon; 
      
      // Build a map of edges to adjacent faces.
      std::map<graphics::Edge, std::vector<graphics::Face>> edge_faces;
      for (const auto& face : this->faces) {
        for (const auto& edge : face.get_edges()) {
          edge_faces[edge].push_back(face);
        }
      }

      // Horizon detection.
      for (const auto& face : visible) {
        for (const auto& edge : face.get_edges()) {
          const auto& adjacent_faces = edge_faces[edge];

          if (adjacent_faces.size() == 1)
            horizon.push_back(edge);

          else if (adjacent_faces.size() == 2) {
            const auto& f1 = adjacent_faces.at(0);
            const auto& f2 = adjacent_faces.at(1);

            bool f1_visible = std::find(visible.begin(), visible.end(), f1) != visible.end();
            bool f2_visible = std::find(visible.begin(), visible.end(), f2) != visible.end();

            if (f1_visible != f2_visible)
              horizon.push_back(edge);
          }
        }
      }

      // Remove visible faces.
      for (const auto& face : visible)
        this->faces.erase(std::remove(this->faces.begin(), this->faces.end(), face), this->faces.end());

      std::vector<graphics::Face> new_faces;
      
      // Create new faces from horizon edges and furthest point.
      for (const auto& edge : horizon) {
        graphics::Face new_face(points, edge.first, edge.second, furthest_point_index);

        // Ensure normal points outwards.
        if (new_face.distance(this->tetra_centroid) > 0)
          new_face.flip();

        new_faces.push_back(new_face);
      }  

      // Collect outside points from visible faces.
      std::set<int> outside_points;
      for (const auto& face : visible) {
        auto outside = face.get_outside_points();
        outside_points.insert(outside.begin(), outside.end());
      }
      outside_points.erase(furthest_point_index);

      // Assign outside points to new faces.
      for (const auto& index : outside_points) {
        auto point = points.at(index);

        for (auto& face : new_faces) {
          if (face.can_see(point)) {
            face.add_outside_point(index);
            break;
          }
        }
        // If no face can see the point, it therefore lies within the hull.
      } 
      this->faces.insert(this->faces.end(), new_faces.begin(), new_faces.end()); 
    }

    // Identify points on the final hull.
    for (const auto& face : this->faces) {
      auto indices = face.get_vertex_indices();
      this->points_on_hull.insert(indices.begin(), indices.end());
    }

    math::Vec3f hull_centroid;
    for (const auto& index : this->points_on_hull)
      hull_centroid = hull_centroid + points.at(index);
    hull_centroid = hull_centroid / this->points_on_hull.size();

    for (const auto& face : this->faces) {
      this->surface_area += face.area();
      this->volume += face.volume(hull_centroid);
    }
  }
}

