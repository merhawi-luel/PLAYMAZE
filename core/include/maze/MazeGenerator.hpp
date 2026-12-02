#pragma once

#include <vector>

#include "maze/MazeGrid.hpp"
#include "maze/Types.hpp"

namespace maze {

struct GenerationResult {
  MazeGrid grid;
  std::vector<Wall> openedInOrder;
  unsigned int seed;
};

// Build a random spanning-tree maze. The same seed gives the same maze.
GenerationResult generateMaze(int rows, int columns, unsigned int seed);

}  // namespace maze
