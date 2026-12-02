#include "TestSupport.hpp"
#include "maze/MazeGrid.hpp"
#include "maze/Validation.hpp"

int main() {
  maze::MazeGrid tree(2, 2);
  tree.openPassage(0, 1);
  tree.openPassage(1, 3);
  tree.openPassage(3, 2);
  const auto valid = maze::validateMaze(tree);
  CHECK(valid.ok);
  CHECK(valid.connected);
  CHECK(valid.acyclic);
  CHECK(valid.correctPassageCount);

  tree.openPassage(2, 0);  // This closes a loop around the four cells.
  const auto invalid = maze::validateMaze(tree);
  CHECK(!invalid.ok);
  CHECK(!invalid.acyclic);
  CHECK(!invalid.correctPassageCount);
  return 0;
}
