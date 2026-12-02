#include "maze/AsciiMaze.hpp"

#include <stdexcept>
#include <vector>

namespace maze {

std::string drawMaze(const MazeGrid& grid, int start, int goal,
                    const std::vector<int>& path) {
  if (start < 0 || start >= grid.cellCount() || goal < 0 ||
      goal >= grid.cellCount()) {
    throw std::out_of_range("Start or goal is outside the maze");
  }
  std::vector<bool> onPath(static_cast<std::size_t>(grid.cellCount()), false);
  for (int cell : path) {
    if (cell < 0 || cell >= grid.cellCount()) {
      throw std::out_of_range("Path contains a cell outside the maze");
    }
    onPath[static_cast<std::size_t>(cell)] = true;
  }

  std::string output;
  for (int column = 0; column < grid.columns(); ++column) {
    output += "+---";
  }
  output += "+\n";

  for (int row = 0; row < grid.rows(); ++row) {
    output += "|";
    for (int column = 0; column < grid.columns(); ++column) {
      const int cell = grid.index(row, column);
      char mark = ' ';
      if (cell == start) mark = 'S';
      else if (cell == goal) mark = 'G';
      else if (onPath[static_cast<std::size_t>(cell)]) mark = '.';
      output += ' ';
      output += mark;
      output += ' ';
      if (column + 1 < grid.columns() && grid.isOpen(cell, cell + 1)) {
        output += ' ';
      } else {
        output += '|';
      }
    }

    // The cell row and its horizontal wall row must be on separate lines.
    output += "\n";
    for (int column = 0; column < grid.columns(); ++column) {
      const int cell = grid.index(row, column);
      output += '+';
      if (row + 1 < grid.rows() && grid.isOpen(cell, cell + grid.columns())) {
        output += "   ";
      } else {
        output += "---";
      }
    }
    output += "+\n";
  }
  return output;
}

}  // namespace maze
