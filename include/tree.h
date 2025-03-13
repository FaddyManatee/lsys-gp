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
#include "vec3.h"

namespace ga {
  struct Node;
  struct Vertex;

  class Tree {
    public:
      Tree(const std::string& str, float length, float angle, float angle_d);
      ~Tree();

      int get_n_nodes();
      int get_n_branches();
      int get_strahler();
      std::string get_lsystem_string();
    
    private:
      Node *root;
      float base_length;
      float base_angle;
      float base_angle_d;

      int n_nodes;
      int n_branches;
 
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      void build_tree(const std::string& str);
      void build_lsystem_string(Node *node, std::string& result);
  };
}

#endif  // TREE_H

