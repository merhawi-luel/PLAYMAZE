#include "maze/Validation.hpp"

#include "maze/DisjointSet.hpp"

namespace maze {

ValidationReport validateMaze(const MazeGrid& grid) {
  const int cellCount = grid.cellCount();
  DisjointSet groups(cellCount);
  bool acyclic = true;
  for (int cell = 0; cell < cellCount; ++cell) {
    for (int neighbor : grid.graph().neighbors(cell)) {
      if (cell < neighbor && !groups.unite(cell, neighbor)) {
        acyclic = false;
      }
    }
  }

  const bool connected = groups.setCount() == 1;
  const bool correctPassageCount = grid.passageCount() == cellCount - 1;
  const bool ok = connected && acyclic && correctPassageCount;

  std::string message;
  if (ok) {
    message = "valid: every cell is connected and there are no loops";
  } else {
    message = "invalid maze:";
    if (!connected) message += " disconnected;";
    if (!acyclic) message += " has a loop;";
    if (!correctPassageCount) message += " wrong passage count;";
  }
  return ValidationReport{connected, acyclic, correctPassageCount, ok, message};
}

}  // namespace maze
