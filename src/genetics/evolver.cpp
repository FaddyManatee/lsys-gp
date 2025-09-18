/*
 * evolver.cpp
 *
 * Date: 15/03/2025 01:51
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <ostream>

#include "include/evolver.h"
#include "../utils/include/random.h"
#include "../graphics/include/graphics.h"

namespace genetics {
  const Tree* Evolver::host_selection_tournament(int gen_index) {
    auto individuals = this->generations.at(gen_index)->get_individuals();

    std::vector<const Tree*> subset;
    int tournament_size = this->config->get_tournament_size();

    for (int i = 0; i < tournament_size; ++i) {
      int index = utils::Random::random_int(0, individuals.size() - 1);
      subset.push_back(individuals.at(index));
    }

    auto winner = *std::max_element(subset.begin(), subset.end(),
      [](const auto& a, const auto& b) {
        return a->get_fitness().get_score() < b->get_fitness().get_score();
      });

    return winner;
  }

  const Tree *Evolver::handle_reproduce(int generation) {
    auto parent = host_selection_tournament(generation);
    
    return new Tree(*parent);
  }

  const Tree *Evolver::handle_crossover(int generation) {
    auto parent_one = host_selection_tournament(generation);
    auto parent_two = host_selection_tournament(generation);
  
    return new Tree(*parent_one, *parent_two);
  }

  const Tree *Evolver::handle_mutation(int generation) {
    int mutation_target_length = this->config->get_mutation_target_length();
    int mutation_max_branch_depth = this->config->get_mutation_max_branch_depth();

    auto parent = host_selection_tournament(generation);
    
    return new Tree(*parent, mutation_target_length, mutation_max_branch_depth);
  }

  void Evolver::start() {
    int max_generation = this->config->get_max_generations();

    // Get genetic operation probabilities from the config.
    float p_reproduce = this->config->get_reproduce_chance();
    float p_crossover = this->config->get_crossover_chance();
    float p_mutation  = this->config->get_mutation_chance();

    std::cout << "Starting evolution..." << std::endl;

    // Repeat until either the maximum fitness or maximum generation has been reached.
    while (this->generation_n <= max_generation) {
      const int current_gen = this->generation_n;

      const auto& generation = this->generations.at(this->generation_n);
      const auto& individuals = generation->get_individuals();

      std::cout << std::setfill('0') << std::setw(3) << this->generation_n
                << ": " << generation->get_average_fitness_score() << std::endl;

      std::vector<const Tree*> next_individuals(individuals.size());

      #pragma omp parallel for
      for (std::size_t i = 0; i < individuals.size(); ++i) {
        float random = utils::Random::random_float(0.0f, 1.0f);

        if (random < p_reproduce) {
          next_individuals[i] = this->handle_reproduce(current_gen);
        }
        else if (random < p_reproduce + p_crossover) {
          next_individuals[i] = this->handle_crossover(current_gen);
        }
        else if (random < p_reproduce + p_crossover + p_mutation) {
          next_individuals[i] = this->handle_mutation(current_gen);
        }
      }

      auto next_generation = new Generation(next_individuals);
      this->generations.push_back(next_generation);
      this->generation_n++;
    }
    std::cout << std::endl;
  }

  void Evolver::save_results(const std::string& path_results) {
    try {
      int n_solutions = this->config->get_n_solutions();
      std::vector<std::pair<int, const Tree*>> all_individuals;

      // Collect all individuals from all generations.
      for (std::size_t i = 0; i < this->generations.size(); ++i) {
        const auto& individuals = this->generations.at(i)->get_individuals();
        for (const auto& tree : individuals)
          all_individuals.emplace_back(i, tree);
      }

      // Ensure the results directory exists.
      if (!std::filesystem::exists(path_results))
        std::filesystem::create_directories(path_results);

      // Write CSV.
      std::ofstream csv(path_results + "/data.csv");
      if (!csv) {
        std::cerr << "Could not write data.csv in: " << path_results << std::endl;
        return;
      }

      // Header.
      csv << "generation,angle,angle_delta,fitness,"
          << "branch_height,branch_straightness,branch_organisation,"
          << "weight_distribution,crown_coverage,crown_volume,crown_isotropy,"
          << "strahler,bifurcation\n";

      for (const auto& [generation, tree] : all_individuals) {
        const auto& fitness = tree->get_fitness();
        csv << generation                              << ","
            << tree->get_angle()                       << ","
            << tree->get_angle_delta()                 << ","
            << fitness.get_score()                     << ","
            << fitness.get_score_branch_height()       << ","
            << fitness.get_score_branch_straightness() << ","
            << fitness.get_score_branch_organisation() << ","
            << fitness.get_score_weight_distribution() << ","
            << fitness.get_score_crown_coverage()      << ","
            << fitness.get_score_crown_volume()        << ","
            << fitness.get_score_crown_isotropy()      << ","
            << fitness.get_score_strahler()            << ","
            << fitness.get_score_bifurcation()         << std::endl;
      }
      csv.close();

      // Sort by descending fitness.
      std::sort(all_individuals.begin(), all_individuals.end(),
        [](const auto& a, const auto& b) {
          return a.second->get_fitness().get_score() > b.second->get_fitness().get_score();
        });

      // Save top N trees to .lsys files.
      for (int i = 0; i < std::min(n_solutions, (int) all_individuals.size()); ++i) {
        const auto& tree = all_individuals.at(i).second;

        std::ostringstream filename;
        filename << path_results << "/tree_" << std::setfill('0') << std::setw(3) << i << ".lsys";

        try {
          tree->to_file(filename.str());
        }
        catch (const std::exception& e) {
          std::cerr << "Error saving tree to " << filename.str() << ": " << e.what() << std::endl;
        }
      }
      std::cout << "Saved results to: " << path_results << std::endl;
    }
    catch (const std::exception& e) {
      std::cerr << "Failed to save results: " << e.what() << std::endl;
    }
  }

  int Evolver::visualise_fittest() {
    const Tree *fittest = nullptr;

    float highest_fitness = -std::numeric_limits<float>::max();

    for (const auto& generation : this->generations) {
      auto individual = generation->get_individuals().at(0);

      // Compare the fitness of this individual with the current fittest.
      if (individual != nullptr && individual->get_fitness().get_score() > highest_fitness) {
        fittest = individual;
        highest_fitness = individual->get_fitness().get_score();
      }
    }
    std::cout << "Visualising fittest individual...\n" << std::endl;
    std::cout << fittest->get_stats() << std::endl;

    graphics::Graphics renderer;
    return renderer.visualise(*fittest);
  }

  Evolver::Evolver(const std::string& path_gen_zero, const std::string& path_config) {
    try {
      // Load the configuration file.
      this->config = new Config(path_config);
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading configuration file: " << e.what() << std::endl;
      throw;
    }

    try {
      // Load the initial generation (first batch of trees/files).
      auto gen_zero = new Generation(path_gen_zero);
      this->generations.push_back(gen_zero);

      // Get the number of trees in the initial generation.
      int n_trees = gen_zero->get_individuals().size();

      // Check if the tournament size is valid (not greater than the number of trees).
      int tournament_size = this->config->get_tournament_size();
      if (tournament_size > n_trees) {
        std::cerr << "Tournament size (" << tournament_size << ") cannot be ";
        std::cerr << "greater than the number of trees in the initial ";
        std::cerr << "generation (" << n_trees << ")";
        std::cerr << std::endl;     
        throw std::invalid_argument("Tournament size exceeds number of available trees!");
      }
    }
    catch (const std::exception& e) {
      std::cerr << "Error loading initial generation: " << e.what() << std::endl;
      throw;
    }
    // We are currently in generation 0.
    this->generation_n = 0;
  }

  Evolver::~Evolver() {
    delete this->config;
    for (const auto& generation : this->generations)
      delete generation;
  }
}

