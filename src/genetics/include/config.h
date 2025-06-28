/*
 * config.h
 *
 * Date: 17/03/2025 00:49
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <string>

namespace genetics {
  class Config {
    public:
      Config(const std::string& config_file_path);

      int   get_n_solutions()               const;
      int   get_max_generations()           const;
      int   get_target_fitness()            const;
      int   get_tournament_size()           const;
      int   get_mutation_target_length()    const;
      int   get_mutation_max_branch_depth() const;
      float get_reproduce_chance()          const;
      float get_crossover_chance()          const;
      float get_mutation_chance()           const;

    private:
      Config() = delete;
    
      int n_solutions;                // Number of most fit individuals to report.
      int max_generations;            // Maximum number of generations to consider.
      int target_fitness;             // Stop evolving if this is reached.
      int tournament_size;            // Tournament size (selection pressure).
      int mutation_target_length;     // Target mutated string size.
      int mutation_max_branch_depth;  // Max branch depth for mutated strings.

      // Probabilities of choosing each genetic operation.
      float p_reproduce;
      float p_crossover;
      float p_mutation;
      
      void  parse_config_file(const std::string& path);
      int   parse_int(const std::string& value, const std::string& key);
      float parse_float(const std::string& value, const std::string& key);
  };
}

#endif  // CONFIG_H

