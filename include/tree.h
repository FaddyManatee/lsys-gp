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
      Tree(const std::string& str, float length, float angle, float angle_d);
      ~Tree();

      int node_count();
      int branch_count();
      int strahler_number();
    
    private:
      Node *root;
      int n_nodes;
      int n_branches;
      float base_length;
      float base_angle;
      float base_angle_d;
      std::string string;

      
      void build_tree();
      void compute_strahler(Node *n);
      void delete_nodes(Node *n);
      void compute_vectors(Node *n, const math::Vec3f& vector, float angle);
      math::Vec3f apply_rotations(const std::string sequence, math::Vec3f vector, float& angle);
  };
}

