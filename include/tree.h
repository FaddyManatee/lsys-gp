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

namespace ga {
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
      
      void build_tree(const std::string& str);
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      void get_string_helper(Node *node, std::string& result);
  };
}

