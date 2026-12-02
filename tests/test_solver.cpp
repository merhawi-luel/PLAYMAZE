#include <stdexcept>

#include "TestSupport.hpp"
#include "maze/MazeGrid.hpp"
#include "maze/MazeSolver.hpp"

int main() {
  // Two routes connect 0 to 2. The top route uses fewer cells.
  maze::MazeGrid grid(2, 3);
  grid.openPassage(0, 1);
  grid.openPassage(1, 2);
  grid.openPassage(0, 3);
  grid.openPassage(3, 4);
  grid.openPassage(4, 5);
  grid.openPassage(5, 2);

  const auto breadthFirst = maze::solveBFS(grid, 0, 2);
  const auto depthFirst = maze::solveDFS(grid, 0, 2);
  CHECK(breadthFirst.found);
  CHECK(depthFirst.found);
  CHECK(breadthFirst.path.size() == 3);
  CHECK(depthFirst.path.size() > breadthFirst.path.size());
  CHECK(breadthFirst.path.front() == 0);
  CHECK(breadthFirst.path.back() == 2);
  for (std::size_t i = 1; i < breadthFirst.path.size(); ++i) {
    CHECK(grid.isOpen(breadthFirst.path[i - 1], breadthFirst.path[i]));
  }
  CHECK(maze::solveBFS(grid, 1, 1).path.size() == 1);
  CHECK_THROWS(maze::solveDFS(grid, -1, 2), std::out_of_range);
  return 0;
}
