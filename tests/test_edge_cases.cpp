#include <stdexcept>

#include "TestSupport.hpp"
#include "maze/MazeGenerator.hpp"
#include "maze/MazeSolver.hpp"

int main() {
  const auto oneCell = maze::generateMaze(1, 1, 7);
  CHECK(oneCell.grid.cellCount() == 1);
  CHECK(oneCell.grid.passageCount() == 0);
  CHECK(maze::solveDFS(oneCell.grid, 0, 0).path.size() == 1);
  CHECK(maze::solveBFS(oneCell.grid, 0, 0).path.size() == 1);

  const auto oneRow = maze::generateMaze(1, 5, 7);
  CHECK(oneRow.grid.passageCount() == 4);
  CHECK(maze::solveBFS(oneRow.grid, 0, 4).path.size() == 5);

  CHECK_THROWS(maze::generateMaze(0, 5, 1), std::invalid_argument);
  CHECK_THROWS(maze::generateMaze(51, 5, 1), std::invalid_argument);
  return 0;
}
