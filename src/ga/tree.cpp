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
#include <tuple>
#include "../../include/tree.h"
#include "../../include/symbols.h"
#include "../../include/mat33.h"

namespace ga {
  struct Node {
    std::vector<Node*> children;
    std::vector<math::Vec3f> vectors;
    std::vector<std::string> segment;
    int branch_id;
    int strahler;
  };

  void DEBUG_print_tree_vectors(Node *n) {
    std::cout << n->branch_id << "/" << n->strahler << ": {";
    for (auto v : n->vectors) {
      std::cout << "(" << v.x << ", " << v.y << ", " << v.z << "), ";
    }
    std::cout << "}" << std::endl;

    for (auto child : n->children) {
      DEBUG_print_tree_vectors(child);
    }
  }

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
  void Tree::compute_strahler(Node *n) {
    if (n->children.empty()) {
        n->strahler = 1;
        return;
    }

    // Vector to hold the Strahler numbers of the children.
    std::vector<int> child_numbers;

    // Recursively compute Strahler numbers for each child.
    for (auto child : n->children) {
        compute_strahler(child);
        child_numbers.push_back(child->strahler);
    }

    // Find the maximum Strahler number of the children.
    int max_strahler = *std::max_element(child_numbers.begin(), child_numbers.end());

    // Count how many children have the maximum Strahler number.
    int count_max = std::count(child_numbers.begin(), child_numbers.end(), max_strahler);

    if (count_max >= 2) { n->strahler = max_strahler + 1; } 
    else { n->strahler = max_strahler; }
  }

  math::Vec3f Tree::apply_rotations(const std::string sequence, math::Vec3f vector, float& angle) {
    for (char c : sequence) {
      switch (c) {
        case symbol::RESET_ANGLE:
          angle = this->base_angle;
          break;
        
        case symbol::DECREASE_ANGLE:
          angle -= this->base_angle_d;
          break;

        case symbol::INCREASE_ANGLE:
          angle += this->base_angle_d;
          break;

        case symbol::YAW_LEFT:
          vector = math::Mat33f::rotate_x(-angle) * vector;
          break;

        case symbol::YAW_RIGHT:
          vector = math::Mat33f::rotate_x(angle)  * vector;
          break;
        case symbol::PITCH_DOWN:
          vector = math::Mat33f::rotate_y(-angle) * vector;
          break;

        case symbol::PITCH_UP:
          vector = math::Mat33f::rotate_y(angle)  * vector;
          break;

        case symbol::ROLL_LEFT:
          vector = math::Mat33f::rotate_z(-angle) * vector;
          break;

        case symbol::ROLL_RIGHT:
          vector = math::Mat33f::rotate_z(angle)  * vector;
          break;
      }
    }
    return vector;
  }

  /*
   * Compute tree vectors.
   */
  void Tree::compute_vectors(Node *n, const math::Vec3f& vector, float angle) {
    if (n->children.empty()) { return; }

    int i = 0;
    for (auto child : n->children) {
      math::Vec3f new_vector = apply_rotations(n->segment.at(i++), vector, angle);
      new_vector = new_vector * n->strahler * this->base_length;
      n->vectors.push_back(new_vector);
      compute_vectors(child, new_vector.normalise(), angle);
    } 
  }

  /*
   * Build an abstract tree representation of an L-system
   * by using move forward 'F' and branch symbols '[' and ']'.
   */
  void Tree::build_tree() {
    std::stack<std::tuple<Node*, std::string, int>> stack;

    Node *current = this->root;
    std::string symbols;
    int branch = 0;

    for (char c : this->string) {
      switch (c) {
        case symbol::MOVE_FORWARD: {
          symbols.push_back(c);

          Node *next = new Node();
          current->branch_id = branch;
          next->branch_id = branch;

          current->children.push_back(next);
          current->segment.push_back(symbols);
          current = next;
          symbols.clear();
          this->n_nodes++;
          break;
        }

        case symbol::START_BRANCH:
          // Save state for when we exit this branch.
          stack.push(std::make_tuple(current, symbols, branch));
          symbols.clear();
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
    this->string = str;
    this->base_angle = angle;
    this->base_angle_d = angle_d;
    this->base_length = length;

    this->root = new Node(); 
    this->n_nodes = 0;
    this->n_branches = 0;

    build_tree();
    compute_strahler(this->root);
    compute_vectors(this->root, math::Vec3f::unit_z(), this->base_angle);
    DEBUG_print_tree_vectors(this->root);
  }

  void Tree::delete_nodes(Node *n) {
    for (auto child : n->children) {
      delete_nodes(child);
    }
    delete n;
  }

  Tree::~Tree() {
    delete_nodes(this->root);
  }
}

