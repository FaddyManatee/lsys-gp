/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <stack>
#include <tuple>
#include "../../include/tree.h"
#include "../../include/symbols.h"
#include "../../include/mat33.h"

namespace ga {
  struct Node {
    std::vector<Node*> children;
    std::vector<math::Vec3f> child_vectors;
    int strahler_number;
  };

  math::Vec3f Tree::apply_rotation(math::Vec3f v, float angle, char symbol) {
    switch (symbol) {
      case symbol::YAW_LEFT:
        return math::Mat33f::rotate_x(-angle) * v;
      case symbol::YAW_RIGHT:
        return math::Mat33f::rotate_x(angle)  * v;
      case symbol::PITCH_DOWN:
        return math::Mat33f::rotate_y(-angle) * v;
      case symbol::PITCH_UP:
        return math::Mat33f::rotate_y(angle)  * v;
      case symbol::ROLL_LEFT:
        return math::Mat33f::rotate_z(-angle) * v;
      case symbol::ROLL_RIGHT:
        return math::Mat33f::rotate_z(angle)  * v;
      default:
        return v;  // No rotation for unrecognised symbols.
    }
  }

  void Tree::build_tree() {
    // Avoid recursive tree building by using a stack.
    std::stack<std::tuple<Node*, math::Vec3f>> stack;
    std::vector<Node*> nodes;

    // Initially, the turtle faces upwards.
    math::Vec3f vector = math::Vec3f::unit_z() * base_length;

    Node *current = root;

    for (int i = 0; i < string.length(); ++i) {
      char symbol = string[i];

      // Check if the symbol is an unexpanded non-terminal (A-Z).
      if (symbol >= 'A' && symbol <= 'Z') { symbol = 'F'; }

      switch (symbol) {
        case 'F': {
          Node *next = new Node();
          current->children.push_back(next);
          current->child_vectors.push_back(vector);
          current = next;
          break;
        }

        case symbol::START_BRANCH:
          // Save state for when we exit this branch.
          stack.push(std::make_tuple(current, vector));
          break;

        case symbol::END_BRANCH:
          if (!stack.empty()) {
            // Restore previous state after exiting this branch.
            auto top = stack.top();
            current = std::get<0>(top);
            vector = std::get<1>(top);
            stack.pop();
          }
          break;

        default:
          vector = apply_rotation(vector, 0.f, symbol);
      }
    }
  }

  Tree::Tree(const std::string& str, float angle, float angle_d, float length, float length_d) {
    string = str;
    base_angle = angle;
    base_angle_d = angle_d;
    base_length = length;
    base_length_d = length_d;

    root = new Node();

    build_tree(); 
  }

  Tree::~Tree() {
    delete_nodes(root);
  }

  void Tree::delete_nodes(Node *n) {
    for (Node *child : n->children) {
      delete_nodes(child);
    }
    delete n;
  }
}

