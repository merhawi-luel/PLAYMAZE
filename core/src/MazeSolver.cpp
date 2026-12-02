#include "maze/MazeSolver.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "maze/Queue.hpp"
#include "maze/Stack.hpp"

namespace maze {
namespace {

void checkCell(const MazeGrid& grid, int cell) {
  if (cell < 0 || cell >= grid.cellCount()) {
    throw std::out_of_range("Start or goal cell is outside the maze");
  }
}

template <typename Frontier>
SolveResult search(const MazeGrid& grid, int start, int goal,
                   Frontier& frontier) {
  checkCell(grid, start);
  checkCell(grid, goal);

  SolveResult result;
  std::vector<bool> visited(static_cast<std::size_t>(grid.cellCount()), false);
  std::vector<int> parent(static_cast<std::size_t>(grid.cellCount()), -1);
  frontier.push(start);
  visited[static_cast<std::size_t>(start)] = true;
  result.maxFrontier = 1;

  while (!frontier.empty()) {
    const int current = frontier.next();
    result.explored.push_back(current);
    if (current == goal) {
      result.found = true;
      break;
    }

    for (int neighbor : grid.graph().neighbors(current)) {
      if (!visited[static_cast<std::size_t>(neighbor)]) {
        visited[static_cast<std::size_t>(neighbor)] = true;
        parent[static_cast<std::size_t>(neighbor)] = current;
        frontier.push(neighbor);
      }
    }
    result.maxFrontier = std::max(result.maxFrontier, frontier.size());
  }

  if (result.found) {
    result.path = reconstructPath(parent, start, goal);
  }
  return result;
}

struct StackFrontier {
  Stack<int> items;
  void push(int cell) { items.push(cell); }
  int next() {
    int cell = items.top();
    items.pop();
    return cell;
  }
  bool empty() const { return items.empty(); }
  int size() const { return items.size(); }
};

struct QueueFrontier {
  Queue<int> items;
  void push(int cell) { items.enqueue(cell); }
  int next() {
    int cell = items.front();
    items.dequeue();
    return cell;
  }
  bool empty() const { return items.empty(); }
  int size() const { return items.size(); }
};

}  // namespace

SolveResult solveDFS(const MazeGrid& grid, int start, int goal) {
  StackFrontier frontier;
  return search(grid, start, goal, frontier);
}

SolveResult solveBFS(const MazeGrid& grid, int start, int goal) {
  QueueFrontier frontier;
  return search(grid, start, goal, frontier);
}

std::vector<int> reconstructPath(const std::vector<int>& parent, int start,
                                 int goal) {
  const int count = static_cast<int>(parent.size());
  if (start < 0 || start >= count || goal < 0 || goal >= count) {
    throw std::out_of_range("Path start or goal is outside the parent list");
  }
  std::vector<int> path;
  for (int cell = goal; cell != -1; cell = parent[static_cast<std::size_t>(cell)]) {
    path.push_back(cell);
    if (cell == start) {
      std::reverse(path.begin(), path.end());
      return path;
    }
    const int next = parent[static_cast<std::size_t>(cell)];
    if (next < -1 || next >= count) {
      throw std::invalid_argument("Parent list contains an invalid cell index");
    }
  }
  return {};  // The goal has no parent chain leading back to the start.
}

}  // namespace maze
