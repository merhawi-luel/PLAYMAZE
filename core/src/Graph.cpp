#include "maze/Graph.hpp"

#include <algorithm>
#include <stdexcept>

namespace maze {

Graph::Graph(int vertexCount) {
  if (vertexCount < 0) {
    throw std::invalid_argument("Graph vertex count cannot be negative");
  }
  neighbors_.resize(static_cast<std::size_t>(vertexCount));
}

int Graph::vertexCount() const { return static_cast<int>(neighbors_.size()); }

int Graph::edgeCount() const { return edgeCount_; }

void Graph::checkVertex(int vertex) const {
  if (vertex < 0 || vertex >= vertexCount()) {
    throw std::out_of_range("Graph vertex is outside the graph");
  }
}

void Graph::addEdge(int first, int second) {
  checkVertex(first);
  checkVertex(second);
  if (first == second) {
    throw std::invalid_argument("An edge must connect two different vertices");
  }
  if (hasEdge(first, second)) {
    return;  // Adding the same passage twice does not create a second edge.
  }
  neighbors_[static_cast<std::size_t>(first)].push_back(second);
  neighbors_[static_cast<std::size_t>(second)].push_back(first);
  ++edgeCount_;
}

bool Graph::hasEdge(int first, int second) const {
  checkVertex(first);
  checkVertex(second);
  const auto& list = neighbors_[static_cast<std::size_t>(first)];
  return std::find(list.begin(), list.end(), second) != list.end();
}

const std::vector<int>& Graph::neighbors(int vertex) const {
  checkVertex(vertex);
  return neighbors_[static_cast<std::size_t>(vertex)];
}

}  // namespace maze
