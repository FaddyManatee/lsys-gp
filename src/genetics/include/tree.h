/*
 * tree.h
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef TREE_H
#define TREE_H

#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

#include "fitness.h"
#include "../../math/mat33f.h"
#include "../../math/vec3f.h"

namespace genetics {
  enum class Flag {
    DEFAULT,
    CROSSOVER,
    MUTATION
  };

  class Vertex {
    public:
      Vertex();

      math::Vec3f get_position()     const;
      char        get_symbol()       const;
      int         get_branch_index() const;
       
      void set_position(const math::Vec3f& position);
      void set_symbol(char symbol);
      void set_branch_index(int index);

    private:
      math::Vec3f position;
      char        symbol;
      int         branch_index;
  };

  class Branch {
    public:
      Branch(const std::vector<Vertex>& vertices);
      Branch(const Branch& other);
      Branch& operator=(const Branch& other);

      std::vector<const Branch*> get_branches()                 const;
      std::vector<const Branch*> get_children()                 const;
      std::vector<Vertex>        get_vertices(bool all)         const;
      std::vector<Vertex>        get_segment_vertices(bool all) const;

      Flag        get_flag()         const;
      math::Vec3f get_centroid()     const;
      float       get_straightness() const;
      float       get_length()       const;
      float       get_weight()       const;
      int         get_strahler()     const;
      int         get_id()           const;

      std::vector<Branch*> get_children_mutable();
      std::vector<Vertex>& get_vertices_mutable();

      void add_child_branch(std::unique_ptr<Branch> child);
  
      void propogate_flag();
      void set_flag(Flag flag);
      void set_strahler(int strahler);
      void set_id(int id);

    private:
      Branch() = delete;

      std::vector<std::unique_ptr<Branch>> children;
      std::vector<Vertex>                  vertices;

      Flag  flag;
      int   strahler;
      int   id;
  };

  class Tree {
    public:
      // Construct a new Tree object from a file.
      Tree(const std::string& file_path, float step_size);
      // Construct a new Tree object from a string.
      Tree(const std::string& string, float angle, float angle_delta, float step_size);
      // Copy Constructor.
      Tree(const Tree& other);
      // Construct a new Tree object via crossover of two existing parent Tree objects.
      Tree(const Tree& donor, const Tree& recipient);
      // Construct a new Tree object by copying an existing one and apply a mutation.
      Tree(const Tree& tree, int target_length, int max_branch_depth);

      void  to_file(const std::string& path) const;

      int   get_n_vertices()     const;
      int   get_n_branches()     const;
      int   get_n_leaves()       const;
      int   get_strahler()       const;
      float get_bifurcation()    const;
      float get_weight()         const;
      float get_angle()          const;
      float get_angle_delta()    const;

      Fitness get_fitness()      const;

      std::string get_stats()    const;
      std::string get_string()   const;

      std::vector<Vertex>        get_leaves()   const;
      std::vector<const Branch*> get_branches() const;

    private:
      Tree() = delete;

      int n_vertices;
      int n_branches;
      int n_leaves;

      std::unique_ptr<Branch>  root;
      std::unique_ptr<Fitness> fitness;

      float step_size;
      float angle;
      float angle_delta;
      float bifurcation;

      // Private methods.
      std::string build_string(const Branch& branch) const;
      std::unique_ptr<Branch> parse_branch(const std::string& str, size_t& position);
      std::unique_ptr<Branch> build_tree(const std::string& str);

      Branch&       select_random_branch(Branch& root);
      const Branch& select_random_branch(const Branch& root);

      void assign_branch_id(Branch& branch, int current_id, int& next_id);
      void collect_strahler_counts(
        const Branch& branch,
        std::vector<int>& counts,
        std::unordered_set<int>& seen_ids
      );
      void compute_strahler(Branch& branch);
      void compute_bifurcation();
      void compute_and_set_fitness();

      void compute_vertex_positions(
        Branch& branch,
        math::Vec3f position,
        math::Vec3f heading,
        float angle
      );

      math::Vec3f apply_rotation(char symbol, math::Vec3f vector, float& angle);
  };
}

#endif  // TREE_H

