#include <utility>
#include <vector>

#include "TestSupport.hpp"
#include "maze/MazeGenerator.hpp"
#include "maze/Validation.hpp"

int main() {
  const std::vector<std::pair<int, int>> sizes = {
      {1, 1}, {1, 5}, {5, 1}, {5, 5}, {10, 10}, {50, 50}};
  for (const auto& size : sizes) {
    const int cells = size.first * size.second;
    const auto first = maze::generateMaze(size.first, size.second, 123);
    const auto second = maze::generateMaze(size.first, size.second, 123);
    CHECK(first.grid.passageCount() == cells - 1);
    CHECK(first.openedInOrder.size() == static_cast<std::size_t>(cells - 1));
    CHECK(maze::validateMaze(first.grid).ok);
    CHECK(first.openedInOrder.size() == second.openedInOrder.size());
    for (std::size_t i = 0; i < first.openedInOrder.size(); ++i) {
      CHECK(first.openedInOrder[i].firstCell == second.openedInOrder[i].firstCell);
      CHECK(first.openedInOrder[i].secondCell == second.openedInOrder[i].secondCell);
    }
  }
  return 0;
}
