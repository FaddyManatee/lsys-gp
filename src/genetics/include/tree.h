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
    int weight;
  };

  class Tree {
    public:
      // Construct a new Tree object from a string.
      Tree(const std::string& str, float angle, float angle_d, float length);
      // Construct a new Tree object via crossover of two existing parent Tree objects.
      Tree(const Tree& donor, const Tree& recipient);
      // Construct a new Tree object by copying an existing one (with the option to mutate the copy).
      Tree(const Tree& tree, bool mutate, int target_length = 0, int max_branch_depth = 0);

      Fitness get_fitness()    const;
      int     get_n_nodes()    const;
      int     get_n_branches() const;
      int     get_strahler()   const;

      std::string get_string()           const;
      std::vector<Vertex> get_vertices() const; 

    private:
      // Private data structure for tree nodes.
      struct Node {
        std::vector<std::unique_ptr<Node>> children;
        
        VertexFlag flag;
        bool       branch_start;
        char       symbol;
        int        strahler;

        Node(char symbol, int strahler, bool branch_start);
        Node(const Node& other);
      };

      // Private fields.
      std::unique_ptr<Node>    root;
      std::unique_ptr<Fitness> fitness;

      float    base_length;
      float    base_angle;
      float    base_angle_d;
      int      n_nodes;
      int      n_branches;

      std::vector<Vertex> vertices;

      // Private methods.
      void  propagate_flag(Node *node, VertexFlag flag);
      void  replace_subtree(Node *recipient_node, std::unique_ptr<Node> donor_subtree);
      Node *get_random_node(Node *node);
 
      void compute_and_set_fitness();
      void build_tree(const std::string& str);
      void build_string(const Node *node, std::string& result) const; 
      void compute_vertices(
        const Node *node,
        math::Vec3f point,
        math::Vec3f heading,
        float       angle,
        std::vector<Vertex>& vertices
      );
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      math::Vec3f apply_rotation(char symbol, math::Vec3f vector, float& angle);
  };
}

#endif  // TREE_H

