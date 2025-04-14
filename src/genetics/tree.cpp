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
#include <utility>
#include <vector>

#include "include/fitness.h"
#include "include/random.h"
#include "include/string.h"
#include "include/symbols.h"
#include "include/tree.h"

namespace genetics {
  // Node constructor.
  Tree::Node::Node(bool branch_start) {
    this->flag = VertexFlag::DEFAULT;
    this->symbol = '\0';
    this->branch_start = branch_start;
    this->branch_id = 0;
    // Updated during tree traversal (compute_strahler).
    this->strahler = 0;
    this->weight = 0;
    this->leaf = false;
  }

  // Node copy constructor.
  Tree::Node::Node(const Node& other) {
    this->flag = other.flag;
    this->symbol = other.symbol;
    this->branch_start = other.branch_start;
    this->branch_id = other.branch_id;
    this->strahler = other.strahler;
    this->weight = other.weight;
    this->leaf = other.leaf;

    // Deep copy the children.
    for (const auto& child : other.children) {
      // Recursively copy each child.
      this->children.push_back(std::make_unique<Node>(*child));
    }
  }

  // Get a random node in a tree via depth-first traversal with reservoir sampling.
  Tree::Node *Tree::get_random_node(Node *node) {
    Node *result = nullptr;
    int count = 0;

    std::stack<Node*> stack;
    stack.push(node);

    while (!stack.empty()) {
      Node *current = stack.top();
      stack.pop();
      count++;

      // Reservoir sampling: Select the current node with probability 1 / count.
      if (Random::random_int() % count == 0)
        result = current;

      for (const auto& child : current->children)
        stack.push(child.get());
    }

    return result;
  }

  // Replace a subtree rooted at the given node with a new subtree.
  void Tree::replace_subtree(Node *recipient_node, std::unique_ptr<Node> donor_subtree) {
    recipient_node->children.clear();
    recipient_node->children.push_back(std::move(donor_subtree));
  }

  // Propagate a vertex flag from a node to all descendants via depth-first traversal.
  void Tree::propagate_flag(Node *node, VertexFlag flag) {
    std::stack<Node*> stack;
    stack.push(node);

    while (!stack.empty()) {
      Node *current = stack.top();
      stack.pop();

      // Do not overwrite existing flags!
      if (current->flag == VertexFlag::DEFAULT)
        current->flag = flag;

      for (const auto& child : current->children)
        stack.push(child.get());
    }
  }

  math::Vec3f Tree::apply_rotation(char symbol, math::Vec3f vector, float& angle) {
    math::Mat33f rotation = math::Mat33f();

    switch (symbol) {
      case Symbol::RESET_ANGLE:
        angle = this->base_angle;
        break;
        
      case Symbol::DECREASE_ANGLE:
        angle -= this->base_angle_d;
        break;

      case Symbol::INCREASE_ANGLE:
        angle += this->base_angle_d;
        break;

      case Symbol::YAW_LEFT:
        rotation = rotation * math::Mat33f::rotate_z(-angle);
        break;

      case Symbol::YAW_RIGHT:
        rotation = rotation * math::Mat33f::rotate_z(angle);
        break;

      case Symbol::PITCH_DOWN:
        rotation = rotation * math::Mat33f::rotate_x(-angle);
        break;

      case Symbol::PITCH_UP:
        rotation = rotation * math::Mat33f::rotate_x(angle);
        break;

      case Symbol::ROLL_LEFT:
        rotation = rotation * math::Mat33f::rotate_y(-angle);
        break;

      case Symbol::ROLL_RIGHT:
        rotation = rotation * math::Mat33f::rotate_y(angle);
        break;
    }

    return rotation * vector;
  }

  void Tree::compute_branch_vertices(
    const Node *node,
    math::Vec3f point,
    math::Vec3f heading,
    float       angle,
    std::unordered_map<int, std::vector<Vertex>>& branches
  ) {

    if (node->children.empty())
      return;

    for (const auto& child : node->children) {
      // If this is an 'F' node (move forward), calculate the new position.
      if (child->symbol == Symbol::MOVE_FORWARD) {
        math::Vec3f vector = heading * this->base_length;
        math::Vec3f new_point = point + vector;

        // Store the new position as a vertex.
        Vertex vertex = {
          .flag = child->flag,
          .position = new_point,
          .leaf = child->leaf,
          .strahler = child->strahler,
          .weight = child->weight,
          .branch_id = child->branch_id
        };
        this->branch_vertices[child->branch_id].push_back(vertex);

        // Update the current position.
        point = new_point;
      }
      // If this is a rotation node, apply the rotation.
      else
        heading = apply_rotation(child->symbol, heading, angle);

      // Recursively visit the child.
      compute_branch_vertices(child.get(), point, heading, angle, branches);
    }
  }

  void Tree::assign_branch_id(Node *node, int current_id, int& next_id) {
    // Assign the current branch ID to the current node.
    node->branch_id = current_id;

    // Leaf node.
    if (node->children.empty())
      return;

    // For each child, decide whether to continue the current branch or start a new one.
    for (const auto& child : node->children) {
      int child_branch_id = 0;
     
      // If the child's Strahler number matches the parent, continue the same branch.
      if (child->strahler == node->strahler) {
        child_branch_id = current_id;
      }
      else {
        child_branch_id = next_id++;
        this->n_branches++;
      }

      assign_branch_id(child.get(), child_branch_id, next_id);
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
    this->n_nodes++;

    if (node->children.empty()) {
      this->n_leaves++;
      node->strahler = 1;
      node->weight = 1;
      node->leaf = true;
      return;
    }
    node->leaf = false;

    int weight_sum   = 0;
    int max_strahler = 0;
    int count_max    = 0;

    // Find and count the children with the maximum Strahler number.
    for (const auto& child : node->children) {
      compute_strahler(child.get());

      if (child->strahler > max_strahler) {
        max_strahler = child->strahler;
        count_max = 1;
      } 
      else if (child->strahler == max_strahler)
        count_max++;

      weight_sum += child->weight;
    }

    node->strahler = (count_max >= 2) ? max_strahler + 1 : max_strahler;
    node->weight = weight_sum;
  }

  /*
   * Bifurcation ratio is a measure for how aggressive branching is.
   * max(strahler) is more of a measure for how complex branching is.
   */
  void Tree::compute_bifurcation_ratio() {
    std::vector<int> strahler_counts(this->root->strahler + 1, 0);

    // Count branches per Strahler order.
    for (const auto& [branch_id, vertices] : this->branch_vertices) {
      if (vertices.empty())
        continue;

      int strahler_order = vertices.front().strahler;
      strahler_counts.at(strahler_order)++;
    }

    // Compute bifurcation ratios Rb(n) = N(n) / N(n+1)
    std::vector<float> bifurcation_ratios;

    for (std::size_t i = 0; i < strahler_counts.size() - 1; ++i) {
      int count_n = strahler_counts.at(i);
      int count_n1 = strahler_counts.at(i + 1);

      if (count_n1 > 0)
        bifurcation_ratios.push_back((float) count_n / count_n1);
    }

    // Average bifurcation ratio.
    if (!bifurcation_ratios.empty()) {
      float sum = 0.0f;
      for (float rb : bifurcation_ratios)
        sum += rb;
      this->bifurcation_ratio = sum / bifurcation_ratios.size();
    }
    else
      this->bifurcation_ratio = 0.0f;
  }
  /*
   * Build an abstract syntax tree representation of an L-system string.
   * Each non-branch symbol creates a new node in the tree.
   */
  void Tree::build_tree(const std::string& str) {
    std::stack<Node*> stack;

    auto current = this->root.get();

    for (size_t i = 0; i < str.size(); ++i) {
      char c = str.at(i);

      switch (c) {
        case Symbol::BRANCH_START: {
          // Push the current node onto the stack.
          stack.push(current);
         
          // Prepare the next node for the next symbol.
          auto next = std::make_unique<Node>(true);  // This node starts a branch.
          current->children.push_back(std::move(next));
          current = current->children.back().get();  // current = next
          break;
        }

        case Symbol::BRANCH_END:
          if (!stack.empty()) {
            current = stack.top();
            stack.pop();

            // Prepare the next node for the next symbol.
            if (i + 1 < str.size() 
                && str.at(i + 1) != Symbol::BRANCH_START
                && str.at(i + 1) != Symbol::BRANCH_END)
            {
              auto next = std::make_unique<Node>(false);
              current->children.push_back(std::move(next));
              current = current->children.back().get();  // current = next
            }
          }
          break;

        default:
          current->symbol = c;

          // Prepare the next node for the next symbol.
          if (i + 1 < str.size()
              && str.at(i + 1) != Symbol::BRANCH_START
              && str.at(i + 1) != Symbol::BRANCH_END)
          {
            auto next = std::make_unique<Node>(false);
            current->children.push_back(std::move(next));
            current = current->children.back().get();  // current = next
          }
          break;
      }
    }
  }

  void Tree::build_string(const Node *node, std::string& result) const {
    if (node->branch_start)
      result += Symbol::BRANCH_START;

    result += node->symbol;

    // Recursively rebuild the L-system string.
    for (const auto& child : node->children)
      build_string(child.get(), result);

    if (node->branch_start)
      result += Symbol::BRANCH_END;
  }


  void Tree::compute_and_set_fitness() {
    this->compute_strahler(this->root.get());

    int id = 0;
    this->assign_branch_id(this->root.get(), id++, id);

    math::Vec3f origin = { 0.0f, 0.0f, 0.0f };    // Initial turtle position.
    math::Vec3f heading = math::Vec3f::unit_y();  // Initial turtle heading (up).

    this->compute_branch_vertices(
      this->root.get(),
      origin,
      heading,
      this->base_angle,
      this->branch_vertices
    );

    this->compute_bifurcation_ratio();

    this->fitness = std::make_unique<Fitness>(*this);
  }


  Tree::Tree(const std::string& str, float angle, float angle_d, float length) {
    this->base_angle = angle;
    this->base_angle_d = angle_d;
    this->base_length = length;

    this->root = std::make_unique<Node>(false);
    this->n_leaves = 0;
    this->n_branches = 0;
    this->n_nodes = 0;

    this->build_tree(str);

    this->compute_and_set_fitness(); 
  }

  // Crossover constructor.
  Tree::Tree(const Tree& donor, const Tree& recipient) {
    // Try to find matching branch_start values between random nodes of each parent.
    Node *random_donor_node = nullptr;
    Node *random_recipient_node = nullptr;

    // Loop until we find a pair of nodes with matching branch_start values.
    while (true) {
      random_donor_node     = get_random_node(donor.root.get());
      random_recipient_node = get_random_node(recipient.root.get());

      // Check if their branch_start values match.
      if (random_donor_node->branch_start == random_recipient_node->branch_start)
        break;
    }

    // Detach the donor's subtree.
    auto detached_subtree = std::make_unique<Node>(*random_donor_node);

    // Replace the recipient node's subtree with the donor's detached subtree.
    replace_subtree(random_recipient_node, std::move(detached_subtree));

    // Flag this node as the start of a genetic operation (crossover).
    propagate_flag(random_recipient_node, VertexFlag::CROSSOVER);

    this->base_angle = (donor.base_angle + recipient.base_angle) / 2;
    this->base_angle_d = (donor.base_angle_d + recipient.base_angle_d) / 2;
    this->base_length = (donor.base_length + recipient.base_length) / 2;
    
    this->root = std::make_unique<Node>(*recipient.root);

    this->compute_and_set_fitness();
  }

  // Copy-or-mutate constructor.
  Tree::Tree(const Tree& tree, bool mutate, int target_length, int max_branch_depth) {
    if (!mutate) {
      this->base_angle = tree.base_angle;
      this->base_angle_d = tree.base_angle_d;
      this->base_length = tree.base_length;

      this->root = std::make_unique<Node>(*tree.root);

      this->n_leaves = tree.n_leaves;
      this->n_branches = tree.n_branches;
      this->n_nodes = tree.n_nodes;
      this->branch_vertices = tree.branch_vertices;

      this->fitness = std::make_unique<Fitness>(*tree.fitness);
    }
    // Handle mutation.
    else {
      String generator(target_length, max_branch_depth);
      std::string string = generator.get_random_string();

      // Determine if the new string is able to start a branch.
      bool can_branch_start = (string.at(0) != Symbol::MOVE_FORWARD);

      // Create a mutated subtree based on the random string.
      auto mutation = Tree(string, tree.base_angle, tree.base_angle_d, tree.base_length);

      Node *random_recipient_node = nullptr;

      // Loop until we find a matching branch_start value between recipient and mutation.
      while (true) {
        random_recipient_node = get_random_node(tree.root.get());

        // Randomly decide whether the recipient node's branch_start should match the mutation.
        bool branch_start = Random::random_int(0, 1);
            
        if ((can_branch_start && branch_start == 1) == random_recipient_node->branch_start)
          break;
      }
      mutation.root->branch_start = random_recipient_node->branch_start;

      // Replace the recipient node's subtree with the mutated subtree.
      replace_subtree(random_recipient_node, std::move(mutation.root));

      // Flag this node as the start of a genetic operation (mutation).
      propagate_flag(random_recipient_node, VertexFlag::MUTATION);

      this->base_angle = tree.base_angle;
      this->base_angle_d = tree.base_angle_d;
      this->base_length = tree.base_length;

      this->root = std::make_unique<Node>(*tree.root);

      this->compute_and_set_fitness();
    }
  }

  Fitness Tree::get_fitness() const {
    return *this->fitness;
  }

  float Tree::get_bifurcation_ratio() const {
    return this->bifurcation_ratio;
  }

  int Tree::get_n_leaves() const {
    return this->n_leaves;
  }

  int Tree::get_n_branches() const {
    return this->n_branches;
  }

  int Tree::get_n_nodes() const {
    return this->n_nodes;
  }

  int Tree::get_max_strahler() const {
    return this->root->strahler;
  }

  // Build the L-system string from the abstract syntax tree.
  std::string Tree::get_string() const {
    std::string result;
    this->build_string(this->root.get(), result);
    return result;
  }

  std::vector<std::vector<Vertex>> Tree::get_branch_vertices() const {
    std::vector<std::vector<Vertex>> result;
    result.reserve(this->branch_vertices.size());

    for (const auto& [branch_id, vertices] : this->branch_vertices)
      result.push_back(vertices);

    return result;
  } 
}

