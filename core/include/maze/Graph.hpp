#pragma once

#include <vector>

namespace maze {

// An undirected graph stored as a list of neighbors for each vertex.
class Graph {
 public:
  explicit Graph(int vertexCount = 0);

  int vertexCount() const;
  int edgeCount() const;
  void addEdge(int first, int second);
  bool hasEdge(int first, int second) const;
  const std::vector<int>& neighbors(int vertex) const;

 private:
  void checkVertex(int vertex) const;

  std::vector<std::vector<int>> neighbors_;
  int edgeCount_ = 0;
};

}  // namespace maze
