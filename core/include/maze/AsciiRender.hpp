#pragma once

#include <string>
#include <vector>

#include "maze/MazeGrid.hpp"

namespace maze {

std::string renderAscii(const MazeGrid& grid,
                        int start = 0,
                        int goal = -1,
                        const std::vector<int>& path = {});

}  // namespace maze
