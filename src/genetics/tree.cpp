/*
 * tree.cpp
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#include <algorithm>
#include <cstddef>
#include <functional>
#include <memory>
#include <fstream>
#include <stack>
#include <string>
#include <unordered_set>
#include <vector>

#include "include/fitness.h"
#include "include/string.h"
#include "include/symbols.h"
#include "include/tree.h"
#include "../utils/include/random.h"

namespace genetics {
  /*
   * VERTEX
   */
  math::Vec3f Vertex::get_position() const {
    return this->position; 
  }

  char Vertex::get_symbol() const {
    return this->symbol;
  }

  int Vertex::get_branch_index() const {
    return this->branch_index;
  }

  void Vertex::set_position(const math::Vec3f& position) {
    this->position = position;
  }

  void Vertex::set_symbol(char symbol) {
    this->symbol = symbol;
  }

  void Vertex::set_branch_index(int index) {
    this->branch_index = index;
  }

  Vertex::Vertex() {
    this->position     = math::Vec3f::zero();
    this->symbol       = '\0';
    this->branch_index = -1;
  }

  /*
   * BRANCH
   */
  std::vector<const Branch*> Branch::get_branches() const {
    std::vector<const Branch*> result;

    std::function<void(const Branch*, int)> visit = [&](const Branch *branch, int parent_id) {
      int current_id = branch->get_id();

      // If this is the start of a new logical branch, add it.
      if (current_id != parent_id)
        result.push_back(branch);

      // Continue traversal for all children.
      for (const auto& child : branch->children)
        visit(child.get(), current_id);
    };

    visit(this, -1);
    return result;
  }

  std::vector<const Branch*> Branch::get_children() const {
    std::vector<const Branch*> result;
    result.reserve(this->children.size());

    for (const auto& child : this->children)
      result.push_back(child.get());
    return result;
  }

  std::vector<Vertex> Branch::get_vertices(bool all) const {
    std::vector<Vertex> collected;

    std::function<void(const Branch*)> gather = [&](const Branch *branch) {
      for (const auto& vertex : branch->vertices) {
        if (all || vertex.get_symbol() == Symbol::MOVE_FORWARD)
          collected.push_back(vertex);
      }

      for (const auto& child : branch->children) {
        if (child->get_id() == branch->get_id())
          gather(child.get());
      }
    };

    gather(this);
    return collected;
  }

  std::vector<Vertex> Branch::get_segment_vertices(bool all) const {
    std::vector<Vertex> filtered;
    for (const auto& vertex : this->vertices) {
      if (all)
        filtered.push_back(vertex);
      else if (!all && vertex.get_symbol() == Symbol::MOVE_FORWARD)
        filtered.push_back(vertex);
    }
    return filtered;
  }

  Flag Branch::get_flag() const {
    return this->flag;
  }

  math::Vec3f Branch::get_centroid() const {
    math::Vec3f centroid;

    const auto& vertices = this->get_vertices(false);

    for (const auto& vertex : vertices)
      centroid = centroid + vertex.get_position();
    
    return centroid / vertices.size();
  }
  
  float Branch::get_straightness() const {
    const auto& vertices = this->get_vertices(false);
    std::size_t n = vertices.size();

    if (n < 3) return 1.0f;

    float total_angle_deviation = 0.0f;

    for (std::size_t i = 1; i + 1 < n; ++i) {
      math::Vec3f prev = vertices.at(i - 1).get_position();
      math::Vec3f curr = vertices.at(i).get_position();
      math::Vec3f next = vertices.at(i + 1).get_position();

      math::Vec3f v1 = (curr - prev).normalise();
      math::Vec3f v2 = (next - curr).normalise();

      float dot = std::clamp(v1.dot(v2), -1.0f, 1.0f);
      float angle = acos(dot);
      total_angle_deviation += angle;
    }

    float max_possible_deviation = M_PI * (n - 2);
    float curvature_ratio = total_angle_deviation / max_possible_deviation;

    // Inverse: 1 = straight, 0 = very curved.
    return std::clamp(1.0f - curvature_ratio, 0.0f, 1.0f);
  }

  float Branch::get_length() const {
    float length = 0.0f;

    const auto& vertices = this->get_vertices(false);

    for (std::size_t i = 1; i < vertices.size(); ++i) {
      auto prev = vertices.at(i - 1).get_position();
      auto next = vertices.at(i).get_position();
      length += (next - prev).magnitude();
    }

    return length;
  }

  float Branch::get_weight() const {
    float total_weight = this->get_length() * this->get_strahler();

    for (const auto& child : this->children)
      total_weight += child->get_weight();
    return total_weight;
  }

  int Branch::get_strahler() const {
    return this->strahler;
  }

  int Branch::get_id() const {
    return this->id;
  }

  std::vector<Branch*> Branch::get_children_mutable() {
    std::vector<Branch*> result;
    result.reserve(this->children.size());

    for (auto& child : this->children)
        result.push_back(child.get());
    return result;
  }

  std::vector<Vertex>& Branch::get_vertices_mutable() {
    return this->vertices;
  }

  void Branch::add_child_branch(std::unique_ptr<Branch> child) {
    this->children.push_back(std::move(child));
  }

  void Branch::propogate_flag() {
    for (auto& child : this->children) {
      if (child->flag == Flag::DEFAULT)
        child->set_flag(this->flag);
      child->propogate_flag();
    }
  }

  void Branch::set_flag(Flag flag) {
    this->flag = flag;
  }
  
  void Branch::set_strahler(int strahler) {
    this->strahler = strahler;
  }

  void Branch::set_id(int id) {
    this->id = id;
  }

  Branch::Branch(const std::vector<Vertex>& vertices) {
    this->flag       = Flag::DEFAULT;
    this->vertices   = vertices;
    this->strahler   = 0;
    this->id         = -1;
  }

  Branch::Branch(const Branch& other) {
    this->flag       = other.flag;
    this->vertices   = other.vertices;
    this->strahler   = other.strahler;
    this->id         = other.id;

    this->children.clear();
    for (const auto& child : other.children)
      this->children.push_back(std::make_unique<Branch>(*child));
  }

  Branch& Branch::operator=(const Branch& other) {
    if (this == &other)
      return *this;

    this->flag       = other.flag;
    this->vertices   = other.vertices;
    this->strahler   = other.strahler;
    this->id         = other.id;

    this->children.clear();
    for (const auto& child : other.children)
      this->children.push_back(std::make_unique<Branch>(*child));

    return *this;
  }
  
  /*
   * TREE
   */
  math::Vec3f Tree::apply_rotation(char symbol, math::Vec3f vector, float& angle) {
    math::Mat33f rotation = math::Mat33f();

    switch (symbol) {
      case Symbol::RESET_ANGLE:
        angle = this->angle;
        break;
        
      case Symbol::DECREASE_ANGLE:
        angle -= this->angle_delta;
        break;

      case Symbol::INCREASE_ANGLE:
        angle += this->angle_delta;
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

  void Tree::compute_vertex_positions(
    Branch& branch,
    math::Vec3f position,
    math::Vec3f heading,
    float angle
  ) {
    
    // For each vertex in this branch:
    for (auto& vertex : branch.get_vertices_mutable()) {
      char symbol = vertex.get_symbol();

      if (symbol == Symbol::MOVE_FORWARD) {
        // Move forward along heading by step_size.
        position = position + heading * this->step_size;

        // Assign this new position to the vertex.
        vertex.set_position(position);
        this->n_vertices++;
      }
      else {
        // Rotate heading accordingly.
        heading = apply_rotation(symbol, heading, angle);
      }
    }

    // Now process child branches recursively
    for (auto& child_branch : branch.get_children_mutable()) {
      // The child branch starts where this branch ended (current position and heading)
      compute_vertex_positions(*child_branch, position, heading, angle);
    }
  }

  void Tree::assign_branch_id(Branch& branch, int current_id, int& next_id) {
    branch.set_id(current_id);

    auto children = branch.get_children_mutable();
    if (children.empty())
      return;

    // Count how many children have the same Strahler number.
    int same_strahler_count = 0;
    for (const auto& child : children) {
      if (child->get_strahler() == branch.get_strahler())
        same_strahler_count++;
    }

    bool same_id_used = false;
    for (auto& child : children) {
      int child_branch_id;

      if (child->get_strahler() == branch.get_strahler() && !same_id_used && same_strahler_count == 1) {
        // Reuse current ID.
        child_branch_id = current_id;
        same_id_used = true;
      }
      else {
        // Assign a new ID.
        child_branch_id = next_id++;
        this->n_branches++;
      }
      assign_branch_id(*child, child_branch_id, next_id);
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
  void Tree::compute_strahler(Branch& branch) {
    // Rule 1.
    auto children = branch.get_children_mutable();

    if (children.empty()) {
      branch.set_strahler(1);
      this->n_leaves++;
      return;
    }

    int max_strahler = 0;
    int count_max    = 0;

    // Compute recursively for children first.
    for (auto& child : children) {
      compute_strahler(*child);

      int child_strahler = child->get_strahler();

      if (child_strahler > max_strahler) {
        max_strahler = child_strahler;
        count_max = 1;
      }
      else if (child_strahler == max_strahler)
        count_max++;
    }

    // Rules 2 and 3.
    int strahler = (count_max >= 2) ? max_strahler + 1 : max_strahler;

    // Rule 4.
    branch.set_strahler(strahler);
  }

  void Tree::collect_strahler_counts(
    const Branch& branch,
    std::vector<int>& counts,
    std::unordered_set<int>& seen_ids
  ) {

    int branch_id = branch.get_id();

    // Only process this branch if its ID has not been counted yet.
    if (!seen_ids.count(branch_id)) {
      seen_ids.insert(branch_id);

      int strahler = branch.get_strahler();
      if (strahler >= (int) counts.size())
        counts.resize(strahler + 1, 0);
      counts.at(strahler)++;
    }

    for (const auto& child : branch.get_children())
      collect_strahler_counts(*child, counts, seen_ids);
  }

  void Tree::compute_bifurcation() {
    std::vector<int> strahler_counts(this->root->get_strahler() + 1, 0);
    std::unordered_set<int> seen_ids;

    // Collect counts of branches per Strahler number.
    collect_strahler_counts(*this->root, strahler_counts, seen_ids);

    // Compute bifurcation ratios Rb(n) = N(n) / N(n+1).
    std::vector<float> ratios;
    for (std::size_t i = 1; i + 1 < strahler_counts.size(); ++i) {
      int count_n  = strahler_counts.at(i);
      int count_n1 = strahler_counts.at(i + 1);

      if (count_n1 > 0)
        ratios.push_back((float) count_n / count_n1);
    }

    // Average the ratios.
    if (!ratios.empty()) {
      float sum = 0.0f;
      for (float ratio : ratios) 
        sum += ratio;
      this->bifurcation = sum / ratios.size();
    }
    else
      this->bifurcation = 0.0f;
  }

  /*
   * Build an abstract syntax tree (AST) representation of an L-system string.
   */
  std::unique_ptr<Branch> Tree::build_tree(const std::string& str) {
    std::size_t position = 0;
    return parse_branch(str, position);
  }

  std::unique_ptr<Branch> Tree::parse_branch(const std::string& str, size_t& position) {
    std::vector<Vertex> vertices;
    std::vector<std::unique_ptr<Branch>> children;

    char meta_symbol = '\0';

    while (position < str.size()) {
      char symbol = str.at(position++);

      if (symbol == Symbol::DEFAULT || symbol == Symbol::CROSSOVER || symbol == Symbol::MUTATION) {
        meta_symbol = symbol;
        continue;
      }
        
      if (symbol == Symbol::BRANCH_END)
        break;  // End of this branch.

      if (symbol == Symbol::BRANCH_START) {
        // Add a branching point marker on the last vertex.
        vertices.back().set_branch_index(children.size());

        // Recursively parse the child branch.
        auto child = parse_branch(str, position);
        children.push_back(std::move(child));
      } 
      else {
        Vertex vertex;
        vertex.set_symbol(symbol);
        vertices.push_back(vertex);
      }
    }

    auto branch = std::make_unique<Branch>(vertices);

    switch (meta_symbol) {
      case Symbol::DEFAULT:
        branch->set_flag(Flag::DEFAULT);
        break;

      case Symbol::CROSSOVER:
        branch->set_flag(Flag::CROSSOVER);
        break;

      case Symbol::MUTATION:
        branch->set_flag(Flag::MUTATION);
        break;
    }

    for (auto& child : children)
      branch->add_child_branch(std::move(child));
    return branch;
  }

  std::string Tree::build_string(const Branch& branch) const {
    std::string result;

    const auto& vertices = branch.get_segment_vertices(true);
    const auto& children = branch.get_children();
  
    char meta_symbol = '\0';
    switch (branch.get_flag()) {
      case Flag::DEFAULT:
        meta_symbol = Symbol::DEFAULT;
        break;

      case Flag::CROSSOVER:
        meta_symbol = Symbol::CROSSOVER;
        break;

      case Flag::MUTATION:
        meta_symbol = Symbol::MUTATION;
        break;
    }

    for (const auto& vertex : vertices) {
      if (vertex.get_symbol() == Symbol::MOVE_FORWARD)
        result += meta_symbol;
      result += vertex.get_symbol();

      if (vertex.get_branch_index() >= 0) {
        result += Symbol::BRANCH_START;
        result += build_string(*children.at(vertex.get_branch_index()));
        result += Symbol::BRANCH_END;
      }
    }
    return result;
  }

  // Build the L-system string from the abstract syntax tree (AST).
  std::string Tree::get_string() const {
    if (this->root->get_vertices(true).empty())
      return "";
    return build_string(*this->root);
  }

  std::string Tree::get_stats() const {
    std::string result;

    result += "Tree Stats:\n";
    result += "-----------\n";
    result += "Nodes:       " + std::to_string(this->n_vertices)            + "\n";
    result += "Branches:    " + std::to_string(this->n_branches)            + "\n";
    result += "Leaves:      " + std::to_string(this->n_leaves)              + "\n";
    result += "Strahler:    " + std::to_string(this->root->get_strahler())  + "\n";
    result += "Bifurcation: " + std::to_string(this->bifurcation)           + "\n\n";

    result += this->fitness->to_string();

    return result;  
  }

  void Tree::to_file(const std::string& path) const {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot open file: " + path);

    out << "a=(" << this->angle << ", " << this->angle_delta << ")" << std::endl;
    out << this->get_string() << std::endl;
    out.close();
  }

  int Tree::get_n_vertices() const {
    return this->n_vertices;
  }

  int Tree::get_n_branches() const {
    return this->n_branches;
  }

  int Tree::get_n_leaves() const {
    return this->n_leaves;
  }

  int Tree::get_strahler() const {
    return this->root->get_strahler();
  }

  float Tree::get_bifurcation() const {
    return this->bifurcation;
  }

  float Tree::get_weight() const {
    return this->root->get_weight();
  }

  float Tree::get_angle() const {
    return this->angle;
  }

  float Tree::get_angle_delta() const {
    return this->angle_delta;
  }

  Fitness Tree::get_fitness() const {
    return *this->fitness;
  }

  std::vector<Vertex> Tree::get_leaves() const {
    std::vector<Vertex> leaves;

    auto logical_branches = this->root->get_branches();

    for (const auto& branch : logical_branches) {
      if (branch->get_strahler() == 1) {
        const auto& vertices = branch->get_vertices(false);
        if (!vertices.empty())
          leaves.push_back(vertices.back());
      }
    }
    return leaves;
  }

  std::vector<const Branch*> Tree::get_branches() const {
    return this->root->get_branches();
  }

  Branch& Tree::select_random_branch(Branch& root) {
    Branch *result = nullptr;
    int count = 0;

    std::unordered_set<int> seen_ids;
    std::stack<Branch*> stack;
    stack.push(&root);

    while (!stack.empty()) {
      Branch *current = stack.top();
      stack.pop();

      int current_id = current->get_id();

      if (seen_ids.insert(current_id).second) {
        count++;
        // Reservoir sampling.
        if (utils::Random::random_int() % count == 0)
          result = current;
      }

      for (auto& child : current->get_children_mutable())
        stack.push(child);
    }

    return *result;
  }

  const Branch& Tree::select_random_branch(const Branch& root) {
    const Branch *result = nullptr;
    int count = 0;

    std::unordered_set<int> seen_ids;
    std::stack<const Branch*> stack;
    stack.push(&root);

    while (!stack.empty()) {
      const Branch *current = stack.top();
      stack.pop();

      int current_id = current->get_id();

      if (seen_ids.insert(current_id).second) {
        count++;
        if (utils::Random::random_int() % count == 0)
          result = current;
      }

      for (const auto& child : current->get_children())
        stack.push(child);
    }

    return *result;
  }

  void Tree::compute_and_set_fitness() {
    this->n_vertices = 0;
    this->n_leaves   = 0;
    this->n_branches = 0;

    this->compute_strahler(*this->root);

    int next_id = 1;
    this->assign_branch_id(*this->root, 0, next_id);
    this->compute_bifurcation();

    auto origin   = math::Vec3f::zero();
    auto heading  = math::Vec3f::unit_y();

    this->compute_vertex_positions(*this->root, origin, heading, this->angle);
    this->fitness = std::make_unique<Fitness>(*this);
  }

  // Constructors.
  Tree::Tree(const std::string& filepath, float step_size) {
    std::ifstream file(filepath);

    if (!file.is_open())
      throw std::runtime_error("Unable to open file: " + filepath);

    float angle;
    float angle_delta;
    std::string string;

    std::string line;
    while (std::getline(file, line)) {
      if (line.empty())
        continue;

      if (line.find("a=") != std::string::npos) {
        size_t start = line.find('(');
        size_t end   = line.find(')');

        if (start == std::string::npos || end == std::string::npos)
          throw std::runtime_error("Malformed angle line in file: " + filepath);

        std::string tuple = line.substr(start + 1, end - start - 1);
        size_t comma_pos = tuple.find(',');

        if (comma_pos == std::string::npos)
          throw std::runtime_error("Malformed angle tuple in file: " + filepath);

        angle       = std::stof(tuple.substr(0, comma_pos));
        angle_delta = std::stof(tuple.substr(comma_pos + 1));
      } 
      else {
        string = line;
        break;
      }
    }

    if (string.empty())
      throw std::runtime_error("No L-system string found in file: " + filepath);

    this->angle       = angle;
    this->angle_delta = angle_delta;
    this->step_size   = step_size;

    this->root = build_tree(string);
  
    this->compute_and_set_fitness();
  }

  Tree::Tree(const std::string& string, float angle, float angle_delta, float step_size) {
    this->angle       = angle;
    this->angle_delta = angle_delta;
    this->step_size   = step_size;

    this->root = build_tree(string);
  
    this->compute_and_set_fitness();
  }

  // Copy constructor.
  Tree::Tree(const Tree& other) {
    this->angle       = other.angle;
    this->angle_delta = other.angle_delta;
    this->step_size   = other.step_size;

    // Deep copy root branch.
    this->root = std::make_unique<Branch>(*other.root);

    this->compute_and_set_fitness();
  }

  // Crossover constructor.
  Tree::Tree(const Tree& donor, const Tree& recipient) {
    this->angle       = (donor.angle + recipient.angle)             / 2;
    this->angle_delta = (donor.angle_delta + recipient.angle_delta) / 2;

    // Recipient and donor trees always use the same step size.
    this->step_size = recipient.step_size;

    // Start from a copy of the recipient.
    this->root = std::make_unique<Branch>(*recipient.root);

    // Select random subtree from donor.
    const Branch& donor_branch = select_random_branch(*donor.root);

    // Select random branch in recipient copy to replace.
    Branch& recipient_branch = select_random_branch(*this->root);

    // Replace and flag as crossover.
    recipient_branch = Branch(donor_branch);
    recipient_branch.set_flag(Flag::CROSSOVER);
    recipient_branch.propogate_flag();

    this->compute_and_set_fitness();
  }

  // Mutate constructor.
  Tree::Tree(const Tree& tree, int target_length, int max_branch_depth) {
    this->angle       = tree.angle;
    this->angle_delta = tree.angle_delta;
    this->step_size   = tree.step_size;

    // Deep copy original tree.
    this->root = std::make_unique<Branch>(*tree.root);

    // Create a mutated subtree.
    String generator(target_length, max_branch_depth);
    std::string string;

    // The subtree must be able to start a new branch.
    do {
      string = generator.get_random_string();
    } while (string.empty() || string.at(0) == Symbol::MOVE_FORWARD);

    const auto mutation = Tree(string, tree.angle, tree.angle_delta, tree.step_size);

    // Select a random branch in the tree to replace with the mutated subtree.
    Branch& branch_to_replace = select_random_branch(*this->root);

    branch_to_replace = Branch(*mutation.root);
    branch_to_replace.set_flag(Flag::MUTATION);
    branch_to_replace.propogate_flag();

    this->compute_and_set_fitness();
  }
}

