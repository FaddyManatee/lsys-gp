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

#include <string>
#include <vector>
#include "mat33.h"

namespace ga {
  struct Attitude;
  struct Node;

  class Tree {
    public:
      Tree(const std::string& str, float length, float angle, float angle_d);
      ~Tree();

      int node_count();
      int branch_count();
      int strahler_number();
      std::string get_string();
    
    private:
      Node *root;
      int n_nodes;
      int n_branches;
      float base_length;
      float base_angle;
      float base_angle_d;
     
      Attitude apply_rotations(const std::string segment, Attitude attitude, float& angle);
      void compute_vectors(Node *node, const Attitude& attitude, float angle);
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      void get_string_helper(Node *node, std::string& result);
      void build_tree(const std::string& str);
  };
}

#endif  // TREE_H

