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
#include <vector>

#include "include/fitness.h"
#include "include/tree.h"

namespace genetics {
  /*
   * Measures branch straightness using the inverse of toruosity:
   *
   * Tortuosity = Length of curve / Distance between its ends.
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
  
  void Fitness::compute_separation_scores(const Tree& tree) {
    // Step 1: Collect branch means/centres and Strahler levels.
    struct Branch {
      int strahler;
      math::Vec3f centre;
    };
    std::vector<Branch> branch_data;

    auto branches = tree.get_branch_vertices();

    float sum_weighted = 0.0f;
    float sum_weights = 0.0f;

    // Gather the mean/centre branch positions and their strahler levels.
    for (const auto& branch : branches) {
      int strahler_index = branch.front().strahler;
      math::Vec3f centre = { 0, 0, 0 };

      float weight = std::powf(strahler_index, 3);  // TODO: Replace with bifurcation ratio.
      sum_weighted += compute_branch_straightness(branch) * weight;
      sum_weights += weight;

      for (const auto& v : branch)
        centre = centre + v.position;

      centre = centre / branch.size();
      branch_data.push_back({ strahler_index, centre });

      this->height += centre.y;
    }
    this->height /= branches.size();
    this->straightness = std::clamp(sum_weighted / sum_weights, 0.0f, 1.0f);

    // Step 2: Calculate spread (different-Strahler branch separation).
    float spread_total = 0.0f;
    int   spread_pairs = 0;

    // Reward separation of branches with different Strahler levels.
    for (size_t i = 0; i < branch_data.size(); ++i) {
      for (size_t j = i + 1; j < branch_data.size(); ++j) {
        int strahler_i = branch_data.at(i).strahler;
        int strahler_j = branch_data.at(j).strahler;

        if (strahler_i != strahler_j) {
          float distance = branch_data.at(i).centre.distance(branch_data.at(j).centre);
      
          if (distance > 0.0f) {
            float strahler_difference = std::abs(strahler_i - strahler_j);
            spread_total += distance * std::log(strahler_difference + 1);
            spread_pairs++;
          }
        }
      }
    }

    // Step 3: Calculate cohesion penalty (reward same-Strahler branch closeness).
    float cohesion_total = 0.0f;
    int   cohesion_pairs = 0;

    // Reward closer branches with same the Strahler level.
    for (size_t i = 0; i < branch_data.size(); ++i) {
      for (size_t j = i + 1; j < branch_data.size(); ++j) {
        if (branch_data.at(i).strahler == branch_data.at(j).strahler) {
          float distance = branch_data.at(i).centre.distance(branch_data.at(j).centre);
          
          if (distance > 0.0f) {
            float penalty = 1.0f / std::powf(distance, 2);

            cohesion_total += penalty;
            cohesion_pairs++;
          }
        }
      }
    }
    // Step 4: Normalise based on the number of pairs.
    this->spread = (spread_pairs > 0) ? spread_total / spread_pairs : 0.0f;
    this->cohesion = (cohesion_pairs > 0) ? cohesion_total / cohesion_pairs : 0.0f;
  }

  void Fitness::init_scores() {
    this->height = 0.0f;
    this->spread = 0.0f;
    this->cohesion = 0.0f;
    this->straightness = 0.0f;
  }

  Fitness::Fitness(const Tree& tree) {
    this->init_scores();
    this->compute_separation_scores(tree);
  }

  Fitness::Fitness(const std::vector<const Tree*>& trees) {
    this->init_scores();

    int n = trees.size();

    // Compute the average fitness of the collection.
    for (const auto& tree : trees) {
      const auto& fitness = tree->get_fitness();
      this->height += fitness.height;
      this->spread += fitness.spread;
      this->cohesion += fitness.cohesion;
      this->straightness += fitness.straightness;
    }
    this->height /= n;
    this->spread /= n;
    this->cohesion /= n;
    this->straightness /= n;
  }

  Fitness::Fitness(const Fitness& other) {
    this->height = other.height;
    this->spread = other.spread;
    this->cohesion = other.cohesion;
    this->straightness = other.straightness;
  }

  float Fitness::get_score() const {
    float fitness = 0.0f;
    float penalty = 0.0f;
    
    fitness += this->height;
    penalty += this->get_separation_score(1.0f, 1.0f);
    //penalty += this->straightness;
    penalty /= 1;
    
    return fitness * penalty;
  }

  float Fitness::get_height_score() const {
    return this->height;
  }
  
  float Fitness::get_spread_score() const {
    return this->spread;
  }

  float Fitness::get_cohesion_score() const {
    return this->cohesion;
  }

  float Fitness::get_straightness_score() const {
    return this->straightness;
  }

  float Fitness::get_separation_score(float spread_weight, float cohesion_weight) const {
    float weighted_spread   = std::powf(this->spread,   spread_weight);
    float weighted_cohesion = std::powf(this->cohesion, cohesion_weight);
    return std::clamp(weighted_spread * weighted_cohesion, 0.0f, 1.0f);
  }
}

