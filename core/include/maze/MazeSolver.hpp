#pragma once

#include <vector>

#include "maze/MazeGrid.hpp"
#include "maze/Types.hpp"

namespace maze {

SolveResult solveDFS(const MazeGrid& grid, int start, int goal);
SolveResult solveBFS(const MazeGrid& grid, int start, int goal);
std::vector<int> reconstructPath(const std::vector<int>& parent, int start,
                                 int goal);

}  // namespace maze
