/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <stack>
#include <tuple>
#include "../../include/tree.h"
#include "../../include/symbols.h"

namespace ga {
  struct Node {
    std::vector<Node*> children;
    std::vector<std::string> segments;
    int branch_id;
    int strahler;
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

  // Helper function to recursively build the L-system string from the tree.
  void Tree::get_string_helper(Node *node, std::string& result) {

    // Sort children and their corresponding segments by branch_id (highest first).
    std::vector<std::pair<Node*, std::string>> child_segment_pairs;
    for (size_t i = 0; i < node->children.size(); ++i) {
      child_segment_pairs.push_back({node->children[i], node->segments[i]});
    }

    std::sort(child_segment_pairs.begin(), child_segment_pairs.end(),
      [](const std::pair<Node*, std::string>& a, const std::pair<Node*, std::string>& b) {
           return a.first->branch_id > b.first->branch_id;
         });

    // Rebuild the string for the current node's child-segment pairs.
    for (const auto& pair : child_segment_pairs) {
      result += pair.second;  // Append the corresponding segment.

      // Recursively rebuild the string from each child.
      get_string_helper(pair.first, result);
    }
  }

  // Infer the L-system string from the underlying tree data structure.
  std::string Tree::get_string() {
    std::string result;

    get_string_helper(this->root, result);
    return result;
  }

  /*
   * Build an abstract tree representation of an L-system
   * by using move forward 'F' and branch symbols '[' and ']'.
   */
  void Tree::build_tree(const std::string& str) {
    std::stack<std::tuple<Node*, std::string, int>> stack;

    std::string symbols;
    int branch = 0;

    Node *current = this->root;

    for (size_t i = 0; i < str.size(); ++i) {
      char c = str.at(i);
      char next_char;

      // Peek next character.
      if (i + 1 < str.size()) {
        next_char = str.at(i + 1);
      }
      else {
        next_char = '\0';
      }

      switch (c) {
        case symbol::MOVE_FORWARD: {
          symbols.push_back(c);

          Node *next = new Node();
          current->branch_id = branch;
          next->branch_id = branch;

          current->children.push_back(next);

          // Keep peeking until we find a non-']' character to close off branches.
          size_t j = i;
          while (next_char == ']') {
            symbols.push_back(next_char);
            ++j;
            if (j + 1 < str.size()) {
              next_char = str.at(j + 1);
            } 
            else {
              next_char = '\0';
            }
          }

          current->segments.push_back(symbols);
          current = next;
          symbols.clear();
          this->n_nodes++;
          break;
        }

        case symbol::START_BRANCH:
          // Save state for when we exit this branch.
          stack.push(std::make_tuple(current, symbols, branch));
          symbols.clear();
          symbols.push_back(c);
          branch++;
          break;

        case symbol::END_BRANCH:
          if (!stack.empty()) {
            // Restore previous state after exiting this branch.
            auto top = stack.top();
            current = std::get<0>(top);
            symbols = std::get<1>(top);
            branch = std::get<2>(top);
            stack.pop();
            this->n_branches++;
          }
          break;

        default:
          symbols.push_back(c);
      }
    }
  }

  int Tree::node_count() {
    return this->n_nodes;
  }

  int Tree::branch_count() {
    return this->n_branches;
  }

  int Tree::strahler_number() {
    return this->root->strahler;
  }

  Tree::Tree(const std::string& str, float length, float angle, float angle_d) {
    this->base_angle = angle;
    this->base_angle_d = angle_d;
    this->base_length = length;

    this->root = new Node(); 
    this->n_nodes = 0;
    this->n_branches = 0;

    build_tree(str);
    compute_strahler(this->root);
  }

  void Tree::delete_nodes(Node *node) {
    for (auto child : node->children) {
      delete_nodes(child);
    }
    delete node;
  }

  Tree::~Tree() {
    delete_nodes(this->root);
  }
}

