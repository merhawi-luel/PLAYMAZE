#include "maze/AsciiRender.hpp"

#include <sstream>

namespace maze {

std::string renderAscii(const MazeGrid& grid,
                        int start,
                        int goal,
                        const std::vector<int>& path) {
  const int rows = grid.rows();
  const int cols = grid.cols();
  const int vCount = grid.cellCount();

  std::vector<bool> onPath(static_cast<std::size_t>(vCount), false);
  for (int cell : path) {
    if (cell >= 0 && cell < vCount) {
      onPath[static_cast<std::size_t>(cell)] = true;
    }
  }

  std::ostringstream out;

  // Top border
  out << '+';
  for (int c = 0; c < cols; ++c) {
    out << "---+";
  }
  out << '\n';

  for (int r = 0; r < rows; ++r) {
    // Cell row
    out << '|';
    for (int c = 0; c < cols; ++c) {
      const int idx = grid.index(r, c);
      char mark = ' ';
      if (idx == start) {
        mark = 'S';
      } else if (idx == goal) {
        mark = 'G';
      } else if (onPath[static_cast<std::size_t>(idx)]) {
        mark = '.';
      }

      out << ' ' << mark << ' ';

      if (c + 1 < cols && grid.isOpen(idx, grid.index(r, c + 1))) {
        out << ' ';
      } else {
        out << '|';
      }
    }
    out << '\n';

    // Bottom walls of row r
    out << '+';
    for (int c = 0; c < cols; ++c) {
      const int idx = grid.index(r, c);
      if (r + 1 < rows && grid.isOpen(idx, grid.index(r + 1, c))) {
        out << "   +";
      } else {
        out << "---+";
      }
    }
    out << '\n';
  }

  return out.str();
}

}  // namespace maze
