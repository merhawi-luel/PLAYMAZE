#pragma once

#include <string>
#include <vector>

#include "maze/MazeGrid.hpp"

namespace maze {

std::string drawMaze(const MazeGrid& grid, int start, int goal,
                    const std::vector<int>& path);

}  // namespace maze
