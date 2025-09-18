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
#include <cstdlib>
#include <iomanip>
#include <string>
#include <sstream>

#include "include/fitness.h"
#include "include/tree.h"
#include "../utils/include/quickhull.h"

#define EPSILON 1e-6

namespace genetics {
  double Fitness::closeness(double actual, double target, double k) {
    return std::exp(-k * std::abs(actual - target));
  }

  void Fitness::compute_score_branch_straightness(
    const std::vector<const Branch*>& branches,
    int max_strahler
  ) {

    double sum_weights  = 0.0;
    double weighted_sum = 0.0;

    for (const auto& branch : branches) {
      int strahler = branch->get_strahler();
      double weight = closeness(strahler, max_strahler, 1.0);

      sum_weights  += weight;
      weighted_sum += branch->get_straightness() * weight;
    }

    this->score_branch_straightness = (sum_weights > 0.0) ? (weighted_sum / sum_weights) : 0.0;
  }

  void Fitness::compute_score_branch_organisation(
    const std::vector<std::pair<math::Vec3f, int>>& points,
    int max_strahler
  ) {

    const double k_r_core  = 1.0;
    const double k_r_same  = 1.0;
    const double k_r_cross = 1.0; 
    const double k         = 200.0;

    int n = points.size();
    std::vector<math::Vec3f> forces(n);

    // Compute centroid of max order points.
    math::Vec3f core;

    int count = 0;
    for (const auto& point : points) {
      if (point.second == max_strahler) {
        core = core + point.first;
        count++;
      }
    }
    core = core / count;
    
    // Repulsion of lower order points from the max order core.
    for (int i = 0; i < n; ++i) {
      auto point = points.at(i);

      int strahler_i = point.second;

      if (strahler_i < max_strahler) {
        math::Vec3f r_vector = point.first - core;
        
        float distance = r_vector.magnitude();
      
        math::Vec3f direction = r_vector / (distance + EPSILON);

        float repulsion_strength = k_r_core * ((max_strahler - strahler_i) / (max_strahler - 1.0f));

        forces.at(i) = forces.at(i) + (direction / std::pow(distance, 2));
        forces.at(i) = forces.at(i) * repulsion_strength;
      }
    }

    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        auto point_i = points.at(i);
        auto point_j = points.at(j);

        // Repulsion between points of the same order to avoid clustering.
        if (point_i.second == point_j.second) {
          math::Vec3f r_vector = point_j.first - point_i.first;

          float distance = r_vector.magnitude();

          math::Vec3f direction = r_vector / (distance + EPSILON);

          math::Vec3f repulsion = direction / (std::pow(distance, 2));
          repulsion = repulsion * -k_r_same;

          // Newton's Third Law.
          forces.at(i) = forces.at(i) + repulsion;
          forces.at(j) = forces.at(j) - repulsion;
        }
        // Repulsion between branches of different orders based on absolute difference.
        else {
          math::Vec3f r_vector = point_j.first - point_i.first;

          float distance = r_vector.magnitude();

          math::Vec3f direction = r_vector / (distance + EPSILON);

          int order_difference = std::abs(point_i.second - point_j.second);

          // Scale the repulsion based on the order difference.
          float scalar = k_r_cross * order_difference;

          math::Vec3f repulsion = direction / (std::pow(distance, 2));
          repulsion = repulsion * -scalar;

          // Newton's Third Law.
          forces.at(i) = forces.at(i) + repulsion;
          forces.at(j) = forces.at(j) - repulsion;
        }
      }
    }

    // Calculate mean force magnitude.
    double mean_force_magnitude = 0.0;
    for (const auto& force : forces)
      mean_force_magnitude += force.magnitude();
    mean_force_magnitude /= forces.size();

    // Calculate a 0-1 reward score based on mean force magnitude.
    this->score_branch_organisation = closeness(mean_force_magnitude, 0.0, k);
  }

  void Fitness::compute_score_weight_distribution(
    const std::vector<const Branch*>& branches,
    float max_weight
  ) {

    const double k = 0.2;
    
    const math::Vec3f gravity = { 0.0f, 0.0f, -1.0f };

    float max_branch_torque = 0.0f;

    for (const auto& branch : branches) {
      float weight = branch->get_weight() / max_weight;

      math::Vec3f centre_of_mass = branch->get_centroid();

      // Get the point where the branch is attached to its parent.
      math::Vec3f attach_point = branch->get_vertices(false).front().get_position();

      // Lever arm vector from attachment point to centre of mass.
      math::Vec3f r = centre_of_mass - attach_point;

      // Force due to gravity.
      math::Vec3f force = gravity * weight;
      math::Vec3f torque = r.cross(force);

      max_branch_torque = std::max(max_branch_torque, torque.magnitude());
    }

    this->score_weight_distribution = closeness(max_branch_torque, 0.0, k);
  }

  void Fitness::compute_scores_crown(const std::vector<Vertex>& leaves) {
    const double k_coverage = 1.0;
    const double k_volume   = 200.0;
    const double k_isotropy = 1.0;
    const double k_aspect   = 1.0;

    const double target_ratio = 1.0;

    std::vector<math::Vec3f> points;
    points.reserve(leaves.size());
    for (const auto& leaf : leaves)
      points.push_back(leaf.get_position());

    auto hull = utils::QuickHull(points);

    double points_on_hull = hull.n_points_on_hull();
    double surface_area = hull.get_surface_area();
    double volume = hull.get_volume();

    if (std::isnan(std::abs(surface_area)) || std::isnan(std::abs(volume))) {
      this->score_crown_coverage = 0.0;
      this->score_crown_volume   = 0.0;
      return;
    }
    
    double sav_ratio = surface_area / (volume + EPSILON);
    double coverage  = points_on_hull / leaves.size();

    this->score_crown_coverage = closeness(coverage,  1.0, k_coverage);
    this->score_crown_volume   = closeness(sav_ratio, 0.0, k_volume);

    // Penalise anisotropic (line-like) XZ spread of leaves.
    double mean_x = 0.0;
    double mean_z = 0.0;

    for (const auto& point : points) {
      mean_x += point.x;
      mean_z += point.z;
    }
    mean_x /= points.size();
    mean_z /= points.size();

    double variance_x = 0.0;
    double variance_z = 0.0;

    for (const auto& point : points) {
      variance_x += std::pow(point.x - mean_x, 2);
      variance_z += std::pow(point.z - mean_z, 2);
    }
    variance_x /= points.size();
    variance_z /= points.size();

    double std_x = std::sqrt(variance_x);
    double std_z = std::sqrt(variance_z);

    double spread_ratio = std::max(std_x, std_z) / (std::min(std_x, std_z) + EPSILON);

    this->score_crown_isotropy = closeness(spread_ratio, 1.0, k_isotropy);

    float min_x =  std::numeric_limits<float>::infinity();
    float max_x = -std::numeric_limits<float>::infinity();
    float min_y =  std::numeric_limits<float>::infinity();
    float max_y = -std::numeric_limits<float>::infinity();
    float min_z =  std::numeric_limits<float>::infinity();
    float max_z = -std::numeric_limits<float>::infinity();

    for (const auto& p : points) {
      min_x = std::min(min_x, p.x); max_x = std::max(max_x, p.x);
      min_y = std::min(min_y, p.y); max_y = std::max(max_y, p.y);
      min_z = std::min(min_z, p.z); max_z = std::max(max_z, p.z);
    }

    double span_x = max_x - min_x;
    double span_z = max_z - min_z;
    double span_y = max_y - min_y;

    double width = (span_x + span_z) / 2;
    double height = span_y;

    double aspect = width / (height + EPSILON);
    this->score_width_height = closeness(aspect, target_ratio, k_aspect);
  }

  void Fitness::init_scores() {
    this->score_branch_height       = 0.0;
    this->score_branch_straightness = 0.0;
    this->score_branch_organisation = 0.0;
    this->score_weight_distribution = 0.0;
    this->score_crown_coverage      = 0.0;
    this->score_crown_volume        = 0.0;
    this->score_crown_isotropy      = 0.0;
    this->score_strahler            = 0.0;
    this->score_bifurcation         = 0.0;
    this->score_width_height        = 0.0;
  }

  std::string Fitness::to_string() const {
    std::ostringstream result;

    result << std::fixed << std::setprecision(16);

    result << "Fitness:\n";
    result << "-------\n";
    result << "Score:  " << this->get_score()               << "\n";
    result << "BH%:    " << this->score_branch_height       << "\n";
    result << "BS^:    " << this->score_branch_straightness << "\n";
    result << "BO^:    " << this->score_branch_organisation << "\n";
    result << "WD^:    " << this->score_weight_distribution << "\n";
    result << "CC^:    " << this->score_crown_coverage      << "\n";
    result << "CV^:    " << this->score_crown_volume        << "\n";
    result << "CI^:    " << this->score_crown_isotropy      << "\n";
    result << "ST^:    " << this->score_strahler            << "\n";
    result << "BF^:    " << this->score_bifurcation         << "\n";
    result << "WH^:    " << this->score_width_height        << "\n";

    return result.str();
  }

  double Fitness::get_score_branch_height() const {
    return this->score_branch_height;
  }

  double Fitness::get_score_branch_straightness() const {
    return this->score_branch_straightness;
  }

  double Fitness::get_score_branch_organisation() const {
    return this->score_branch_organisation;
  }

  double Fitness::get_score_weight_distribution() const {
    return this->score_weight_distribution;
  }

  double Fitness::get_score_crown_coverage() const {
    return this->score_crown_coverage;
  }

  double Fitness::get_score_crown_volume() const {
    return this->score_crown_volume;
  }

  double Fitness::get_score_crown_isotropy() const {
    return this->score_crown_isotropy;
  }

  double Fitness::get_score_strahler() const {
    return this->score_strahler;
  }

  double Fitness::get_score_bifurcation() const {
    return this->score_bifurcation;
  }

  double Fitness::get_score_widht_height() const {
    return this->score_width_height;
  }

  double Fitness::get_score() const {
    double penalty = this->score_branch_height;
    double weight  = this->score_weight_distribution;

    double crown     = 3.0 / ((1 / std::max(this->score_crown_coverage, EPSILON)) +
                              (1 / std::max(this->score_crown_volume,   EPSILON)) +
                              (1 / std::max(this->score_crown_isotropy, EPSILON)));

    double branch    = 2.0 / ((1 / std::max(this->score_branch_straightness, EPSILON)) +
                              (1 / std::max(this->score_branch_organisation, EPSILON)));

    double structure = 3.0 / ((1 / std::max(crown,  EPSILON)) +
                              (1 / std::max(branch, EPSILON)) +
                              (1 / std::max(weight, EPSILON)));

    double size      = 3.0 / ((1 / std::max(this->score_strahler,     EPSILON)) +
                              (1 / std::max(this->score_bifurcation,  EPSILON)) +
                              (1 / std::max(this->score_width_height, EPSILON)));

    double reward    = 2.0 / ((1 / std::max(structure, EPSILON)) +
                              (1 / std::max(size,      EPSILON)));

    return penalty + reward; 
  }

  Fitness::Fitness(const Tree& tree) {
    this->init_scores();

    auto branches = tree.get_branches();
    int max_strahler = tree.get_strahler();

    std::vector<std::pair<math::Vec3f, int>> endpoints;

    // Compute height penalty and endpoints.
    for (const auto& branch : branches) {
      double strahler = branch->get_strahler();

      const auto& vertices = branch->get_vertices(false);
      const auto& start = vertices.front().get_position();
      const auto& end   = vertices.back().get_position();

      endpoints.emplace_back(end, strahler);

      // Penalise downward growth.
      float delta_y = end.y - start.y;
      if (delta_y < 0)
        this->score_branch_height -= std::abs(delta_y);
    }
    // Set scores.
    this->score_branch_height /= branches.size();
    this->score_branch_height = std::clamp(this->score_branch_height, -1.0, 0.0);
 
    this->score_strahler    = closeness(max_strahler, 8, 2);
    this->score_bifurcation = closeness(tree.get_bifurcation(), 3, 1);

    this->compute_score_branch_straightness(branches, max_strahler);
    this->compute_score_branch_organisation(endpoints, max_strahler);
    this->compute_score_weight_distribution(branches, tree.get_weight());
    this->compute_scores_crown(tree.get_leaves());
  }

  Fitness::Fitness(const std::vector<const Tree*>& trees) {
    this->init_scores();

    int n = trees.size();

    // Compute the average fitness scores of the collection.
    for (const auto& tree : trees) {
      const auto& fitness = tree->get_fitness();

      this->score_branch_height       += fitness.score_branch_height;
      this->score_branch_straightness += fitness.score_branch_straightness;
      this->score_branch_organisation += fitness.score_branch_organisation;
      this->score_weight_distribution += fitness.score_weight_distribution;
      this->score_crown_coverage      += fitness.score_crown_coverage;
      this->score_crown_volume        += fitness.score_crown_volume;
      this->score_crown_isotropy      += fitness.score_crown_isotropy;
      this->score_strahler            += fitness.score_strahler;
      this->score_bifurcation         += fitness.score_bifurcation;
      this->score_width_height        += fitness.score_width_height;
    }
    this->score_branch_height       /= n;
    this->score_branch_straightness /= n;
    this->score_branch_organisation /= n;
    this->score_weight_distribution /= n;
    this->score_crown_coverage      /= n;
    this->score_crown_volume        /= n;
    this->score_crown_isotropy      /= n;
    this->score_strahler            /= n;
    this->score_bifurcation         /= n;
    this->score_width_height        /= n;
  }

  Fitness::Fitness(const Fitness& other) {
    this->score_branch_height       = other.score_branch_height;
    this->score_branch_straightness = other.score_branch_straightness;
    this->score_branch_organisation = other.score_branch_organisation;
    this->score_weight_distribution = other.score_weight_distribution;
    this->score_crown_coverage      = other.score_crown_coverage;
    this->score_crown_volume        = other.score_crown_volume;
    this->score_crown_isotropy      = other.score_crown_isotropy;
    this->score_strahler            = other.score_strahler;
    this->score_bifurcation         = other.score_bifurcation;
    this->score_width_height        = other.score_width_height;
  }
}

