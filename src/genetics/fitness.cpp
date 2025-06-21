/*
 * fitness.cpp
 *
 * Date: 15/03/2025 03:38
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cmath>
#include <cstddef>

#include "include/fitness.h"
#include "include/tree.h"

#define EPSILON 1e-6f

namespace genetics {
  math::Vec3f Fitness::compute_branch_centroid(const std::vector<Vertex>& branch) {
    math::Vec3f centroid;  

    for (const auto& vertex : branch)
      centroid = centroid + vertex.position;
    
    return centroid / branch.size();
  }  

  /*
   * Measures branch straightness using the inverse of toruosity:
   *
   * Tortuosity = Length of curve / Distance between its endpoints.
   */ 
  float Fitness::compute_branch_straightness(const std::vector<Vertex>& branch) {
    if (branch.size() < 2)
      return 0.0f;

    float distance = branch.front().position.distance(branch.back().position);

    float curve_length = 0.0f;

    for (std::size_t i = 1; i < branch.size(); ++i)
      curve_length += branch.at(i - 1).position.distance(branch.at(i).position);

    if (curve_length == 0.0f)
      return 0.0f;

    return distance / curve_length;
  }

  float Fitness::compute_score_straightness(const std::vector<std::vector<Vertex>>& branches, int max_strahler) {
    std::vector<int> count_by_order(max_strahler + 1);
 
    // Count the number of branches per order.
    for (const auto& branch : branches)
      count_by_order.at(branch.front().strahler)++;

    float weighted_sum = 0.0f;
    float sum_weights  = 0.0f;

    for (const auto& branch : branches) {
      float weight = 1.0f / count_by_order.at(branch.front().strahler);

      weighted_sum += compute_branch_straightness(branch) * weight;
      sum_weights  += weight;
    }
    return weighted_sum / sum_weights;
  }

  //float Fitness::closeness_score(float actual, float target, float k) {
  //  return std::exp(-k * std::abs(actual - target));
  //}

  float Fitness::compute_score_organisation(
    std::vector<std::pair<math::Vec3f, int>> centroids,
    int max_strahler
  ) {

    // TODO: Grab from the configuration file.
    const float k_r_core = 1.0f;
    const float k_r_same = 1.0f;
    const float k        = .13f;

    int n = centroids.size();

    std::vector<math::Vec3f> forces(n);

    // Compute centroid of max order (s_max) points, i.e., the core.
    math::Vec3f core;

    int count = 0;
    for (const auto& centroid : centroids) {
      if (centroid.second == max_strahler) {
        core = core + centroid.first;
        count++;
      }
    }
    core = core / count;
    
    // Repulsion of lower order points from the max order core.
    for (int i = 0; i < n; ++i) {
      auto centroid = centroids.at(i);

      int s_i = centroid.second;

      if (s_i < max_strahler) {
        math::Vec3f r_vector = centroid.first - core;
        
        float distance = r_vector.magnitude();
      
        math::Vec3f direction = r_vector / (distance + EPSILON);

        float repulsion_strength = k_r_core * ((max_strahler - s_i) / (max_strahler - 1.0f));
        
        forces.at(i) = forces.at(i) + (direction / std::pow(distance, 2));
        forces.at(i) = forces.at(i) * repulsion_strength;
      }
    }

    // Repulsion between points of the same order (to avoid clustering).
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        auto centroid_i = centroids.at(i);
        auto centroid_j = centroids.at(j);

        if (centroid_i.second == centroid_j.second) {
          math::Vec3f r_vector = centroid_j.first - centroid_i.first;

          float distance = r_vector.magnitude();

          math::Vec3f direction = r_vector / (distance + EPSILON);

          math::Vec3f repulsion = direction / (std::pow(distance, 2));
          repulsion = repulsion * -k_r_same;

          // Newton's Third Law.
          forces.at(i) = forces.at(i) + repulsion;
          forces.at(j) = forces.at(j) - repulsion;
        }
      }
    }

    // Calculate mean force magnitude (the lower this value, the better).
    float mean_force_magnitude = 0.0f;
    for (const auto& force : forces)
      mean_force_magnitude += force.magnitude();
    mean_force_magnitude /= forces.size();

    // Return a 0-1 reward score based on mean force magnitude.
    return std::exp(-k * std::abs(mean_force_magnitude));
  }

  float Fitness::compute_score_coverage(std::vector<std::pair<math::Vec3f, int>> centroids) {
    std::vector<math::Vec3f> points;

    // Accumulate positional data.
    for (const auto& centroid : centroids)
      points.push_back(centroid.first);

    // Compute the convex hull of the point cloud.

    // Return a 0-1 reward score based on the surface area to volume ratio of the tree's crown.
    return 0.0f;
    // return std::exp(-k * std::abs(hull.surface_area / hull.volume))
  }

  void Fitness::init_scores() {
    this->score_height       = 0.0f;
    this->score_straightness = 0.0f;
    this->score_organisation = 0.0f;
    this->score_coverage     = 0.0f;
  }

  Fitness::Fitness(const Tree& tree) {
    this->init_scores();

    auto branches = tree.get_branch_vertices();

    std::vector<std::pair<math::Vec3f, int>> branch_centroids;

    for (const auto& branch : tree.get_branch_vertices()) {
      this->score_height += branch.back().position.y - branch.front().position.y;

      // Group the branch centroid with its order.
      auto centroid = compute_branch_centroid(branch);
      int strahler = branch.front().strahler;
      branch_centroids.push_back(std::make_pair(centroid, strahler));
    }
    this->score_straightness = compute_score_straightness(branches, tree.get_max_strahler()); 
    this->score_organisation = compute_score_organisation(branch_centroids, tree.get_max_strahler());
    this->score_coverage     = compute_score_coverage(branch_centroids);
  }

  Fitness::Fitness(const std::vector<const Tree*>& trees) {
    this->init_scores();

    int n = trees.size();

    // Compute the average fitness of the collection.
    for (const auto& tree : trees) {
      const auto& fitness = tree->get_fitness();

      this->score_height       += fitness.score_height;
      this->score_straightness += fitness.score_straightness;
      this->score_organisation += fitness.score_organisation;
      this->score_coverage     += fitness.score_coverage;
    }
    this->score_height       /= n;
    this->score_straightness /= n;
    this->score_organisation /= n;
    this->score_coverage     /= n;
  }

  Fitness::Fitness(const Fitness& other) {
    this->score_height       = other.score_height;
    this->score_straightness = other.score_straightness;
    this->score_organisation = other.score_organisation;
    this->score_coverage     = other.score_coverage;
  }

  float Fitness::get_score() const {
    float base = this->score_height;

    // ARITHMETIC MEAN.
    //float reward = 0.0f;
    //reward += this->score_straightness;
    //reward += this->score_organisation;
    //reward /= 2;

    // HARMONIC MEAN.
    float reward = 2.0f / ((1 / std::max(this->score_straightness, EPSILON)) +
                           (1 / std::max(this->score_organisation, EPSILON)));

    return base * reward; 
  }
}

