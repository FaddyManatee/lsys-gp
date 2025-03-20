/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstdlib>
#include <stack>
#include <vector>
#include "../../include/fitness.h"
#include "../../include/symbols.h"
#include "../../include/tree.h"

namespace genetics {
  struct Node {
    std::vector<Node*> children;
    char symbol;
    int  strahler;
    bool branch_start;

    Node(char symbol, int strahler, bool branch_start) {
      this->symbol = symbol;
      this->strahler = strahler;
      this->branch_start = branch_start;
    }

    // Copy constructor.
    Node(const Node& other) {
      this->symbol = other.symbol;
      this->strahler = other.strahler;
      this->branch_start = other.branch_start;

      // Deep copy the children.
      for (auto child : other.children) {
        // Recursively copy each child.
        this->children.push_back(new Node(*child));
      }
    }
  };

  // Get a random node in a tree via depth-first traversal.
  Node *Tree::get_random_node(Node *node) {
    std::vector<Node*> nodes;
    collect_all_nodes(node, nodes);

    // Select a random node from this collection.
    int random_index = std::rand() % nodes.size();
    return nodes.at(random_index);
  }

  // Collect all nodes from the tree into a vector.
  void Tree::collect_all_nodes(Node *node, std::vector<Node*>& nodes) {
    nodes.push_back(node);
    for (auto child : node->children) {
      collect_all_nodes(child, nodes);
    }
  }

  // Replace a subtree rooted at the given node with a new subtree.
  void Tree::replace_subtree(Node *recipient_node, Node *donor_subtree) {
    recipient_node->children.clear();
    recipient_node->children.push_back(donor_subtree);
  }

  math::Vec3f Tree::apply_rotation(char c, math::Vec3f vector, float& angle) {
    math::Mat33f rotation = math::Mat33f();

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
        rotation = rotation * math::Mat33f::rotate_z(-angle);
        break;

      case symbol::YAW_RIGHT:
        rotation = rotation * math::Mat33f::rotate_z(angle);
        break;

      case symbol::PITCH_DOWN:
        rotation = rotation * math::Mat33f::rotate_x(-angle);
        break;

      case symbol::PITCH_UP:
        rotation = rotation * math::Mat33f::rotate_x(angle);
        break;

      case symbol::ROLL_LEFT:
        rotation = rotation * math::Mat33f::rotate_y(-angle);
        break;

      case symbol::ROLL_RIGHT:
        rotation = rotation * math::Mat33f::rotate_y(angle);
        break;
    }

    return rotation * vector;
  }

  void Tree::compute_vertices(
    const Node *node,
    float angle,
    math::Vec3f point,
    math::Vec3f heading,
    std::vector<Vertex>& vertices
  ) {

    if (node->children.empty())
      return;

    for (auto child : node->children) {
      // If this is a rotation node, apply the rotation.
      if (child->symbol != symbol::MOVE_FORWARD)
        heading = this->apply_rotation(child->symbol, heading, angle);

      // If this is an 'F' node (move forward), calculate the new position.
      if (child->symbol == symbol::MOVE_FORWARD) {
        math::Vec3f vector = heading * this->base_length;
        math::Vec3f new_point = point + vector;

        // Store the new position as a vertex.
        Vertex vertex = {
          .position = new_point,
          .weight = child->strahler
        };
        vertices.push_back(vertex);

        // Update the current position.
        point = new_point;
      }

      // Recursively visit the child.
      this->compute_vertices(child, angle, point, heading, vertices);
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
        this->compute_strahler(child);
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
    std::stack<Node *> stack;

    auto current = this->root;

    for (size_t i = 0; i < str.size(); ++i) {
      char c = str.at(i);

      switch (c) {
        case symbol::START_BRANCH: {
          this->n_branches++;
          this->n_nodes++;
          // Push the current node onto the stack.
          stack.push(current);
         
          // Prepare the next node for the next symbol.
          auto next = new Node('\0', 0, true);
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
                && str.at(i + 1) != symbol::END_BRANCH)
            {
              this->n_nodes++;
              
              auto next = new Node('\0', 0, false);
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
              && str.at(i + 1) != symbol::END_BRANCH)
          {
            this->n_nodes++;

            auto next = new Node('\0', 0, false);
            current->children.push_back(next);
            current = next;
          }
          break;
      }
    }
  }

  void Tree::build_lsystem_string(const Node *node, std::string& result) const {
    if (node->branch_start)
      result += symbol::START_BRANCH;

    result += node->symbol;

    // Recursively rebuild the L-system string.
    for (auto child : node->children)
      this->build_lsystem_string(child, result);

    if (node->branch_start)
      result += symbol::END_BRANCH;
  }

  Tree::Tree(const std::string& str, float length, float angle, float angle_d) {
    this->base_angle = angle;
    this->base_angle_d = angle_d;
    this->base_length = length;

    this->root = new Node('\0', 0, false);
    this->n_nodes = 1;
    this->n_branches = 0;

    this->build_tree(str);
    this->compute_strahler(this->root);

    math::Vec3f origin  = { 0.f, 0.f, 0.f };      // Initial turtle position.
    math::Vec3f heading = math::Vec3f::unit_y();  // Initial turtle heading (up).
    this->compute_vertices(this->root, this->base_angle, origin, heading, this->vertices);

    this->fitness = new Fitness(*this);
  }

  Tree::Tree(const Tree& donor, const Tree& recipient) {
    // Try to find matching branch_start values between random nodes of each parent.
    Node *random_donor_node = nullptr;
    Node *random_recipient_node = nullptr;

    // Loop until we find a pair of nodes with matching branch_start values.
    while (true) {
      random_donor_node = get_random_node(donor.root);
      random_recipient_node = get_random_node(recipient.root);

      // Check if their branch_start values match.
      if (random_donor_node->branch_start == random_recipient_node->branch_start) {
        break;
      }
    }

    // Detach the donor's subtree.
    auto detached_subtree = new Node(*random_donor_node);

    // Replace the recipient node's subtree with the donor's detached subtree.
    replace_subtree(random_recipient_node, detached_subtree);

    this->base_angle = (donor.base_angle + recipient.base_angle) / 2;
    this->base_angle_d = (donor.base_angle_d + recipient.base_angle_d) / 2;
    this->base_length = (donor.base_length + recipient.base_length) / 2;
    
    this->root = new Node(*recipient.root);
    //this->update_node_branch_count(this->root);

    // Recompute Strahler number and vertices for the new tree structure.
    this->compute_strahler(this->root);

    math::Vec3f origin  = { 0.f, 0.f, 0.f };      // Initial turtle position.
    math::Vec3f heading = math::Vec3f::unit_y();  // Initial turtle heading (up).
    this->compute_vertices(this->root, this->base_angle, origin, heading, this->vertices);

    this->fitness = new Fitness(*this);
  }

  Tree::Tree(const Tree& tree, bool mutate) {
    if (!mutate) {
      // Make a deep copy of the tree.
      this->base_angle = tree.base_angle;
      this->base_angle_d = tree.base_angle_d;
      this->base_length = tree.base_length;

      this->root = new Node(*tree.root);

      this->n_nodes = tree.n_nodes;
      this->n_branches = tree.n_branches;
      this->vertices = tree.vertices;

      this->fitness = new Fitness(*tree.fitness);
    }
    else {
      // Saving mutation for later...
    }
  }

  Fitness Tree::get_fitness() const {
    return *this->fitness;
  }

  int Tree::get_n_nodes() const {
    return this->n_nodes;
  }

  int Tree::get_n_branches() const {
    return this->n_branches;
  }

  int Tree::get_strahler() const {
    return this->root->strahler;
  }

  // Build the L-system string from the abstract syntax tree.
  std::string Tree::get_lsystem_string() const {
    std::string result;
    this->build_lsystem_string(this->root, result);
    return result;
  }

  std::vector<Vertex> Tree::get_vertices() const {
    return this->vertices;
  }

  void Tree::delete_nodes(Node *node) {
    for (auto child : node->children)
      this->delete_nodes(child);
    delete node;
  }

  Tree::~Tree() {
    this->delete_nodes(this->root);
    delete this->fitness;
  }
}

