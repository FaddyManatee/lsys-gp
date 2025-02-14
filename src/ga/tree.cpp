/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <cstddef>
#include <stack>
#include <tuple>
#include "../../include/tree.h"
#include "../../include/symbols.h"
#include "../../include/mat33.h"

namespace ga {
  struct Node {
    std::vector<Node*> children;
    std::vector<math::Vec3f> child_vectors;
    int strahler;
    int branch_id;
  };

  void Tree::apply_rotation(math::Vec3f& v, float angle, char symbol) {
    switch (symbol) {
      case symbol::YAW_LEFT:
        v = math::Mat33f::rotate_x(-angle) * v;
      case symbol::YAW_RIGHT:
        v = math::Mat33f::rotate_x(angle)  * v;
      case symbol::PITCH_DOWN:
        v = math::Mat33f::rotate_y(-angle) * v;
      case symbol::PITCH_UP:
        v = math::Mat33f::rotate_y(angle)  * v;
      case symbol::ROLL_LEFT:
        v = math::Mat33f::rotate_z(-angle) * v;
      case symbol::ROLL_RIGHT:
        v = math::Mat33f::rotate_z(angle)  * v;
    }
  }

  void Tree::build_tree() {
    // Avoid recursive tree building by using a stack.
    std::stack<std::tuple<Node*, math::Vec3f, float, float, int>> stack;
    std::vector<Node*> nodes;

    // Initially, the turtle faces upwards.
    math::Vec3f vector = math::Vec3f::unit_z() * base_length;
    float angle = base_angle;
    float length = base_length;
    int branch = 0;

    Node *current = root;

    for (size_t i = 0; i < string.length(); ++i) {
      char symbol = string[i];

      switch (symbol) {
        case symbol::RESET_ANGLE:
          angle = base_angle;
          break;

        case symbol::INCREASE_ANGLE:
          angle += base_angle_d;
          break;

        case symbol::DECREASE_ANGLE:
          angle -= base_angle_d;
          break;

        case symbol::INCREASE_LENGTH:
          length *= base_length_d;
          vector = vector.normalise() * length;
          break;

        case symbol::DECREASE_LENGTH:
          length /= base_length_d;
          vector = vector.normalise() * length;
          break;

        case symbol::MOVE_FORWARD: {
          Node *next = new Node();
          current->children.push_back(next);
          current->child_vectors.push_back(vector);
          current->branch_id = branch;
          current = next;
          n_nodes++;
          break;
        }

        case symbol::START_BRANCH:
          // Save state for when we exit this branch.
          stack.push(std::make_tuple(current, vector, angle, length, branch++));
          break;

        case symbol::END_BRANCH:
          if (!stack.empty()) {
            // Restore previous state after exiting this branch.
            auto top = stack.top();
            current = std::get<0>(top);
            vector = std::get<1>(top);
            angle = std::get<2>(top);
            length = std::get<3>(top);
            branch = std::get<4>(top);
            stack.pop();
            n_branches++;
          }
          break;

        default:
          apply_rotation(vector, angle, symbol);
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
    n_nodes = 0;
    n_branches = 0;

    build_tree(); 
  }

  int Tree::node_count() {
    return n_nodes;
  }

  int Tree::branch_count() {
    return n_branches;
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

