/*
 * tree.h
 *
 * Date: 12/02/2025 22:16
 * Author: Thomas Morton
 * Email: sc21tam@leeds.ac.uk
 * ID: 201492718
 */
#ifndef TREE_H
#define TREE_H

#include <string>
#include <vector>
#include "fitness.h"
#include "mat33.h"
#include "vec3.h"

namespace genetics {
  struct Node;

  struct Vertex {
    math::Vec3f position;
    int weight;
  };

  class Tree {
    public:
      Tree(const std::string& str, float length, float angle, float angle_d);
      ~Tree();

      Fitness get_fitness()    const;
      int     get_n_nodes()    const;
      int     get_n_branches() const;
      int     get_strahler()   const;

      std::string get_lsystem_string()   const;
      std::vector<Vertex> get_vertices() const; 

    private:
      Node    *root;
      Fitness *fitness;
      float    base_length;
      float    base_angle;
      float    base_angle_d;
      int      n_nodes;
      int      n_branches;

      std::vector<Vertex> vertices;
 
      void build_tree(const std::string& str);
      void build_lsystem_string(const Node *node, std::string& result) const; 
      void compute_vertices(
        const Node *node,
        float angle,
        math::Vec3f point,
        math::Vec3f heading,
        std::vector<Vertex>& vertices
      );
      void compute_strahler(Node *node);
      void delete_nodes(Node *node);
      math::Vec3f apply_rotation(char symbol, math::Vec3f vector, float& angle);
  };
}

#endif  // TREE_H

