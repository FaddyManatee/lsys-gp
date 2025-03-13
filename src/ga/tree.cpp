/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>
#include "../../include/tree.h"
#include "../../include/symbols.h"

namespace ga {
  struct Node {
    std::vector<Node*> children;
    char symbol;
    int strahler;
    bool branch_start;

    Node(char symbol, int strahler, bool branch_start) {
      this->symbol = symbol;
      this->strahler = strahler;
      this->branch_start = branch_start;
    }
  };

  /*
   * Strahler number / Horton-Strahler number
   * 
   * 1) If the node is a leaf, its Strahler number is 1.
   * 
   * 2) If the node has one child with Strahler number i, and all other children
   *    have Strahler numbers less than i, then the Strahler number of the node
   *    is i again.
   *
   * 3) If the node has two or more children with Strahler number i, and no
   *    children with greater number, then the Strahler number of the node
   *    is i+1.
   *
   *  4) The Strahler number of a tree is the number of its root node.
   */ 
  void Tree::compute_strahler(Node *node) {
    if (node->children.empty()) {
        node->strahler = 1;
        return;
    }

    // Vector to hold the Strahler numbers of the children.
    std::vector<int> child_numbers;

    // Recursively compute Strahler numbers for each child.
    for (auto child : node->children) {
        compute_strahler(child);
        child_numbers.push_back(child->strahler);
    }

    // Find the maximum Strahler number of the children.
    int max_strahler = *std::max_element(child_numbers.begin(), child_numbers.end());

    // Count how many children have the maximum Strahler number.
    int count_max = std::count(child_numbers.begin(), child_numbers.end(), max_strahler);

    if (count_max >= 2)
      node->strahler = max_strahler + 1;
    else 
      node->strahler = max_strahler;
  }

  /*
   * Build an abstract syntax tree representation of an L-system string.
   * Each non-branch symbol creates a new node in the tree.
   */
  void Tree::build_tree(const std::string& str) {
    std::stack<Node*> stack;

    Node *current = this->root;

    for (size_t i = 0; i < str.size(); ++i) {
      char c = str.at(i);

      switch (c) {
        case symbol::START_BRANCH: {
          this->n_branches++;
          this->n_nodes++;
          // Push the current node onto the stack.
          stack.push(current);
         
          // Prepare the next node for the next symbol.
          Node *next = new Node('\0', 0, true);
          current->children.push_back(next);
          current = next;
          break;
        }

        case symbol::END_BRANCH:
          if (!stack.empty()) {
            current = stack.top();
            stack.pop();

            // Prepare the next node for the next symbol.
            if (i + 1 < str.size() 
                && str.at(i + 1) != symbol::START_BRANCH
                && str.at(i + 1) != symbol::END_BRANCH) {

              this->n_nodes++;
              
              Node *next = new Node('\0', 0, false);
              current->children.push_back(next);
              current = next;
            }
          }
          break;

        default:
          current->symbol = c;

          // Prepare the next node for the next symbol.
          if (i + 1 < str.size()
              && str.at(i + 1) != symbol::START_BRANCH
              && str.at(i + 1) != symbol::END_BRANCH) {

            this->n_nodes++;

            Node *next = new Node('\0', 0, false);
            current->children.push_back(next);
            current = next;
          }
          break;
      }
    }
  }

  void Tree::build_lsystem_string(Node *node, std::string& result) {
    if (node->branch_start)
      result += symbol::START_BRANCH;

    result += node->symbol;

    // Recursively rebuild the L-system string.
    for (Node *child : node->children) {
      build_lsystem_string(child, result);
    }

    if (node->branch_start)
      result += symbol::END_BRANCH;
  }

  // Build the L-system string from the abstract syntax tree.
  std::string Tree::get_lsystem_string() {
    std::string result;
    build_lsystem_string(this->root, result);
    return result;
  }

  Tree::Tree(const std::string& str, float length, float angle, float angle_d) {
    this->base_angle = angle;
    this->base_angle_d = angle_d;
    this->base_length = length;

    this->root = new Node('\0', 0, false);
    this->n_nodes = 1;
    this->n_branches = 0;

    build_tree(str);
    compute_strahler(this->root);
  }

  int Tree::get_n_nodes() {
    return this->n_nodes;
  }

  int Tree::get_n_branches() {
    return this->n_branches;
  }

  int Tree::get_strahler() {
    return this->root->strahler;
  }

  void Tree::delete_nodes(Node *node) {
    for (auto child : node->children)
      delete_nodes(child);
    delete node;
  }

  Tree::~Tree() {
    delete_nodes(this->root);
  }
}

