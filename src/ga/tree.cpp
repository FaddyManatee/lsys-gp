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
#include <vector>
#include "../../include/tree.h"
#include "../../include/symbols.h"

namespace ga {
  struct Attitude {
    math::Vec3f heading;
    math::Vec3f normal;
    // up vector if needed = cross_product(heading, normal)
  };

  struct Node {
    std::vector<Attitude> attitudes;
    std::vector<Node*> children;
    std::vector<std::string> segments;
    int node_id;
    int branch_id;
    int strahler;
  };

  Attitude Tree::apply_rotations(const std::string segment, Attitude attitude, float& angle) {
    math::Mat33f rotation = math::Mat33f();

    for (char c : segment) {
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


        // Yaw Left (around Y-axis).
        case symbol::YAW_LEFT:
          rotation = rotation * math::Mat33f::rotate_y(-angle);
          break;

        // Yaw Right (around Y-axis).
        case symbol::YAW_RIGHT:
          rotation = rotation * math::Mat33f::rotate_y(angle);
          break;

        // Pitch Down (around X-axis).
        case symbol::PITCH_DOWN:
           rotation = rotation * math::Mat33f::rotate_x(-angle);
           break;

        // Pitch Up (around X-axis).
        case symbol::PITCH_UP:
          rotation = rotation * math::Mat33f::rotate_x(angle);
          break;

        // Roll Left (around Z-axis).
        case symbol::ROLL_LEFT:
          rotation = rotation * math::Mat33f::rotate_z(-angle);
          break;

        // Roll Right (around Z-axis).
        case symbol::ROLL_RIGHT:
          rotation = rotation * math::Mat33f::rotate_z(angle);
          break;
      }
    }
    attitude.heading = rotation * attitude.heading;
    attitude.normal = rotation * attitude.normal;
    
    return attitude;
  }

  /*
   * Compute tree vectors.
   */
  void Tree::compute_vectors(Node *node, const Attitude& attitude, float angle) {
    if (node->children.empty()) 
      return;

    int i = 0;
    for (auto child : node->children) {
      Attitude new_attitude = apply_rotations(node->segments.at(i++), attitude, angle);
      new_attitude.heading = new_attitude.heading.normalise();
      new_attitude.normal  = new_attitude.normal.normalise();
      node->attitudes.push_back(new_attitude);

      //std::cout << "(" << new_attitude.heading.x << ", " << new_attitude.heading.y;
      //std::cout << "," << new_attitude.heading.z << ")" << std::endl;
      //std::cout << "(" << new_attitude.normal.x << ", " << new_attitude.normal.y;
      //std::cout << ", " << new_attitude.normal.z << ")" << std::endl << std::endl;

      compute_vectors(child, new_attitude, angle);
    }
  }

  // https://miabellaai.net/
  void DEBUG_print_vertices(Node *node, float x, float y, float z) {
    std::cout << "#" << node->node_id << "::";
    std::cout << "" << x << "::";
    std::cout << "" << y << "::";
    std::cout << "" << z << "::";
    std::cout << 0 << "::";
    std::cout << (node->strahler * 5) + 10 << "::";
    std::cout << node->strahler << "::";
    std::cout << "1" << "::";
    if (node->node_id == 0) { std::cout << "1" << "::"; } else { std::cout << "0" << "::"; }
    std::cout << "0" << "::";
    std::cout << "0" << "::";
    std::cout << "0" << ";";
    std::cout << std::endl;

    int i = 0;
    for (auto child : node->children) {
      math::Vec3f v = node->attitudes.at(i).heading * 20;
      DEBUG_print_vertices(child, x + v.x , y + v.y, z + v.z);
      ++i;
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
          current->node_id = this->n_nodes;
          next->node_id = this->n_nodes + 1;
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

  // Infer the L-system string from the underlying tree data structure.
  std::string Tree::get_string() {
    std::string result;

    get_string_helper(this->root, result);
    return result;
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

    // Initial turtle attitude.
    Attitude attitude = {
      .heading = math::Vec3f::unit_z(),
      .normal  = math::Vec3f::unit_x()
    };
    compute_vectors(this->root, attitude, this->base_angle);

    DEBUG_print_vertices(this->root, 0.0f, 0.0f, 0.0f);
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

