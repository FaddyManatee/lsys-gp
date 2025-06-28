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
#include <unordered_map>
#include <vector>

#include "fitness.h"
#include "../../math/mat33f.h"
#include "../../math/vec3f.h"

namespace genetics {
  enum VertexFlag {
    DEFAULT,
    CROSSOVER,
    MUTATION
  };

  struct Vertex {
    VertexFlag  flag;
    math::Vec3f position;
    bool        leaf;
    int         strahler;
    int         weight;
    int         branch_id;
  };

  class Tree {
    public:
      // Construct a new Tree object from a string.
      Tree(const std::string& str, float angle, float angle_d, float length);
      // Construct a new Tree object via crossover of two existing parent Tree objects.
      Tree(const Tree& donor, const Tree& recipient);
      // Construct a new Tree object by copying an existing one (with the option to mutate the copy).
      Tree(const Tree& tree, bool mutate, int target_length = 0, int max_branch_depth = 0);

      Fitness get_fitness()           const;
      float   get_bifurcation_ratio() const;
      int     get_n_leaves()          const;
      int     get_n_branches()        const;
      int     get_n_nodes()           const;
      int     get_max_strahler()      const;

      std::string get_string()                               const;
      std::vector<std::vector<Vertex>> get_branch_vertices() const; 

    private:
      Tree() = delete;

      // Private data structure for tree nodes.
      struct Node {
        std::vector<std::unique_ptr<Node>> children;
        
        VertexFlag flag;
        bool       branch_start;
        bool       leaf;
        char       symbol;
        int        strahler;
        int        weight;
        int        branch_id;

        Node(bool branch_start);
        Node(const Node& other);
      };

      // Private fields.
      std::unique_ptr<Node>    root;
      std::unique_ptr<Fitness> fitness;

      float    base_length;
      float    base_angle;
      float    base_angle_d;
      float    bifurcation;
      int      n_leaves;
      int      n_branches;
      int      n_nodes;

      std::unordered_map<int, std::vector<Vertex>> branch_vertices;

      // Private methods.
      void  propagate_flag(Node *node, VertexFlag flag);
      void  replace_subtree(Node *recipient_node, std::unique_ptr<Node> donor_subtree);
      Node *get_random_node(Node *node);
 
      void compute_and_set_fitness();
      void compute_bifurcation_ratio();
      void build_tree(const std::string& str);
      void build_string(const Node *node, std::string& result) const; 
      void compute_branch_vertices(
        const Node *node,
        math::Vec3f point,
        math::Vec3f heading,
        float       angle,
        std::unordered_map<int, std::vector<Vertex>>& branches
      );
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      void assign_branch_id(Node *node, int current_id, int& next_id);
      math::Vec3f apply_rotation(char symbol, math::Vec3f vector, float& angle);
  };
}

#endif  // TREE_H

