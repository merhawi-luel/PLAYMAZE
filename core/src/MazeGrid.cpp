#include "maze/MazeGrid.hpp"

#include <cstdlib>
#include <stdexcept>

namespace maze {
namespace {

int checkedCellCount(int rows, int columns) {
  if (rows < 1 || columns < 1 || rows > 50 || columns > 50) {
    throw std::invalid_argument("Rows and columns must each be between 1 and 50");
  }
  return rows * columns;
}

}  // namespace

MazeGrid::MazeGrid(int rows, int columns)
    : rows_(rows), columns_(columns), graph_(checkedCellCount(rows, columns)) {}

int MazeGrid::rows() const { return rows_; }
int MazeGrid::columns() const { return columns_; }
int MazeGrid::cellCount() const { return rows_ * columns_; }

bool MazeGrid::inBounds(int row, int column) const {
  return row >= 0 && row < rows_ && column >= 0 && column < columns_;
}

int MazeGrid::index(int row, int column) const {
  if (!inBounds(row, column)) {
    throw std::out_of_range("Cell coordinates are outside the maze");
  }
  return row * columns_ + column;
}

int MazeGrid::rowOf(int cell) const {
  if (cell < 0 || cell >= cellCount()) {
    throw std::out_of_range("Cell index is outside the maze");
  }
  return cell / columns_;
}

int MazeGrid::columnOf(int cell) const {
  if (cell < 0 || cell >= cellCount()) {
    throw std::out_of_range("Cell index is outside the maze");
  }
  return cell % columns_;
}

void MazeGrid::openPassage(int firstCell, int secondCell) {
  const int firstRow = rowOf(firstCell);
  const int firstColumn = columnOf(firstCell);
  const int secondRow = rowOf(secondCell);
  const int secondColumn = columnOf(secondCell);
  const int distance = std::abs(firstRow - secondRow) +
                       std::abs(firstColumn - secondColumn);
  if (distance != 1) {
    throw std::invalid_argument("A passage must join neighboring cells");
  }
  graph_.addEdge(firstCell, secondCell);
}

bool MazeGrid::isOpen(int firstCell, int secondCell) const {
  return graph_.hasEdge(firstCell, secondCell);
}

std::vector<Wall> MazeGrid::allWalls() const {
  std::vector<Wall> walls;
  walls.reserve(static_cast<std::size_t>(rows_ * (columns_ - 1) +
                                        columns_ * (rows_ - 1)));
  for (int row = 0; row < rows_; ++row) {
    for (int column = 0; column < columns_; ++column) {
      const int here = index(row, column);
      if (column + 1 < columns_) {
        walls.push_back({here, index(row, column + 1)});
      }
      if (row + 1 < rows_) {
        walls.push_back({here, index(row + 1, column)});
      }
    }
  }
  return walls;
}

const Graph& MazeGrid::graph() const { return graph_; }
int MazeGrid::passageCount() const { return graph_.edgeCount(); }

}  // namespace maze
