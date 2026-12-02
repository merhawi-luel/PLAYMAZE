#include <stdexcept>

#include "TestSupport.hpp"
#include "maze/Graph.hpp"
#include "maze/MazeGrid.hpp"

int main() {
  maze::Graph graph(3);
  graph.addEdge(0, 1);
  graph.addEdge(1, 2);
  graph.addEdge(0, 1);  // A duplicate does not add a second edge.
  CHECK(graph.vertexCount() == 3);
  CHECK(graph.edgeCount() == 2);
  CHECK(graph.hasEdge(1, 0));
  CHECK(graph.neighbors(1).size() == 2);
  CHECK_THROWS(graph.addEdge(-1, 0), std::out_of_range);

  maze::MazeGrid grid(3, 4);
  CHECK(grid.cellCount() == 12);
  CHECK(grid.index(1, 2) == 6);
  CHECK(grid.rowOf(6) == 1);
  CHECK(grid.columnOf(6) == 2);
  CHECK(grid.allWalls().size() == 17);
  grid.openPassage(0, 1);
  CHECK(grid.isOpen(1, 0));
  CHECK_THROWS(grid.openPassage(0, 5), std::invalid_argument);
  CHECK_THROWS(grid.index(3, 0), std::out_of_range);
  return 0;
}
