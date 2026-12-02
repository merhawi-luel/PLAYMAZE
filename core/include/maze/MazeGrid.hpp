#pragma once

#include <vector>

#include "maze/Graph.hpp"
#include "maze/Types.hpp"

namespace maze {

// A rectangular maze. Cell (row, column) has index row * columns + column.
class MazeGrid {
 public:
  MazeGrid(int rows, int columns);

  int rows() const;
  int columns() const;
  int cellCount() const;
  bool inBounds(int row, int column) const;
  int index(int row, int column) const;
  int rowOf(int cell) const;
  int columnOf(int cell) const;

  void openPassage(int firstCell, int secondCell);
  bool isOpen(int firstCell, int secondCell) const;
  std::vector<Wall> allWalls() const;
  const Graph& graph() const;
  int passageCount() const;

 private:
  int rows_;
  int columns_;
  Graph graph_;
};

}  // namespace maze
