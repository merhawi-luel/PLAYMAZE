#pragma once

#include <vector>

namespace maze {

// A wall is the possible connection between two neighboring cells.
struct Wall {
  int firstCell = 0;
  int secondCell = 0;
};

// Everything the search algorithms report about one run.
struct SolveResult {
  bool found = false;
  std::vector<int> explored;
  std::vector<int> path;
  int maxFrontier = 0;
};

}  // namespace maze
