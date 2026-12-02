#include <exception>
#include <iostream>
#include <string>

#include "maze/AsciiMaze.hpp"
#include "maze/MazeGenerator.hpp"
#include "maze/MazeSolver.hpp"
#include "maze/Validation.hpp"

int main(int argc, char* argv[]) {
  int rows = 10;
  int columns = 10;
  unsigned int seed = 42;

  try {
    if (argc > 1) rows = std::stoi(argv[1]);
    if (argc > 2) columns = std::stoi(argv[2]);
    if (argc > 3) seed = static_cast<unsigned int>(std::stoul(argv[3]));
    if (argc > 4) {
      std::cerr << "Usage: maze_demo [rows columns [seed]]\n";
      return 1;
    }

    const maze::GenerationResult generated = maze::generateMaze(rows, columns, seed);
    const int start = 0;
    const int goal = generated.grid.cellCount() - 1;
    const maze::SolveResult bfs = maze::solveBFS(generated.grid, start, goal);
    const maze::SolveResult dfs = maze::solveDFS(generated.grid, start, goal);
    const maze::ValidationReport check = maze::validateMaze(generated.grid);

    std::cout << "Maze: " << rows << " rows x " << columns
              << " columns (seed " << generated.seed << ")\n";
    std::cout << "Validation: " << check.message << "\n\n";
    std::cout << maze::drawMaze(generated.grid, start, goal, bfs.path) << "\n";
    std::cout << "DFS explored " << dfs.explored.size() << " cells; path length "
              << dfs.path.size() << " cells.\n";
    std::cout << "BFS explored " << bfs.explored.size() << " cells; path length "
              << bfs.path.size() << " cells.\n";
  } catch (const std::exception& error) {
    std::cerr << "Could not run maze: " << error.what() << "\n";
    std::cerr << "Usage: maze_demo [rows columns [seed]] (sizes 1..50)\n";
    return 1;
  }
  return 0;
}
