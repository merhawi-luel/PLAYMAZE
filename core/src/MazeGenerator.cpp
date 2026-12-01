#include "maze/MazeGenerator.hpp"

#include <random>
#include <utility>

#include "maze/DisjointSet.hpp"
#include "maze/Shuffle.hpp"

namespace maze {

GenerationResult generateMaze(int rows, int columns, unsigned int seed) {
  MazeGrid grid(rows, columns);
  std::vector<Wall> possibleWalls = grid.allWalls();
  std::mt19937 random(seed);
  fisherYatesShuffle(possibleWalls, random);

  DisjointSet groups(grid.cellCount());
  std::vector<Wall> openedInOrder;
  if (grid.cellCount() > 1) {
    openedInOrder.reserve(static_cast<std::size_t>(grid.cellCount() - 1));
  }

  for (const Wall& wall : possibleWalls) {
    // unite() is false when these cells are already connected; opening
    // that wall would create a loop, so we skip it.
    if (groups.unite(wall.firstCell, wall.secondCell)) {
      grid.openPassage(wall.firstCell, wall.secondCell);
      openedInOrder.push_back(wall);
      if (static_cast<int>(openedInOrder.size()) == grid.cellCount() - 1) {
        break;
      }
    }
  }
  return GenerationResult{std::move(grid), std::move(openedInOrder), seed};
}

}  // namespace maze
