#include <cstdlib>
#include <iostream>

#include "maze/AsciiRender.hpp"
#include "maze/KruskalGenerator.hpp"
#include "maze/Solvers.hpp"
#include "maze/Validation.hpp"

int main(int argc, char* argv[]) {
  int rows = 10;
  int cols = 10;
  unsigned int seed = 42;

  if (argc >= 3) {
    rows = std::atoi(argv[1]);
    cols = std::atoi(argv[2]);
  }
  if (argc >= 4) {
    seed = static_cast<unsigned int>(std::strtoul(argv[3], nullptr, 10));
  }

  if (rows <= 0 || cols <= 0) {
    std::cerr << "Usage: cli_demo [rows cols [seed]]\n";
    return 1;
  }

  const maze::GenerationResult gen = maze::generateMazeKruskal(rows, cols, seed);
  const maze::ValidationReport report = maze::validateMaze(gen.grid);

  const int start = 0;
  const int goal = gen.grid.cellCount() - 1;
  const maze::SolveResult dfs = maze::solveDFS(gen.grid, start, goal);
  const maze::SolveResult bfs = maze::solveBFS(gen.grid, start, goal);

  std::cout << "Maze " << rows << "x" << cols << " (seed=" << gen.seedUsed << ")\n";
  std::cout << "Validation: " << (report.ok ? "PASS" : "FAIL") << " - " << report.message << "\n\n";
  std::cout << maze::renderAscii(gen.grid, start, goal, bfs.path) << "\n";
  std::cout << "DFS -> explored: " << dfs.exploredCount << ", path: " << dfs.pathLength
            << ", maxFrontier: " << dfs.maxFrontier << ", time: " << dfs.timeMicros << " us\n";
  std::cout << "BFS -> explored: " << bfs.exploredCount << ", path: " << bfs.pathLength
            << ", maxFrontier: " << bfs.maxFrontier << ", time: " << bfs.timeMicros << " us\n";
  return 0;
}
