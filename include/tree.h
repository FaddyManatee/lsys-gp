/*
 * tree.h
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <string>
#include <vector>
#include "vec3.h"

namespace ga {
  struct Node;

  class Tree {
    public:
      Tree(const std::string& str, float angle, float angle_d, float length, float length_d);
      ~Tree();

      int node_count();
      int branch_count();
      int strahler_number();
    
    private:
      Node *root;
      int n_nodes;
      int n_branches;
      float base_angle;
      float base_angle_d;
      float base_length;
      float base_length_d;
      std::string string;

      void build_tree();
      void compute_strahler(Node *n);
      void delete_nodes(Node *n);
      void apply_rotation(math::Vec3f& v, float angle, char symbol);
  };
}

