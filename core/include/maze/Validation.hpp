#pragma once

#include <string>

#include "maze/MazeGrid.hpp"

namespace maze {

struct ValidationReport {
  bool connected = false;
  bool acyclic = false;
  bool correctPassageCount = false;
  bool ok = false;
  std::string message;
};

ValidationReport validateMaze(const MazeGrid& grid);

}  // namespace maze
