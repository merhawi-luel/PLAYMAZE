# Phase 2 Progress Report — Maze Generator and Solver (`PLAYMAZE`)

## 1. Goal & Scope
Phase 2 delivers the C++17 algorithmic core, custom data structures, unit test suite, and a command-line demonstration for rectangular maze generation, validation, solving, and ASCII rendering. The web interface and WebAssembly integration are deferred to the next phase.

---

## 2. Implemented Features & Data Structures

| Component | Files | Implementation Details |
|---|---|---|
| **Graph** | `core/include/maze/Graph.hpp`, `core/src/Graph.cpp` | Undirected adjacency-list graph (`std::vector<std::vector<int>>`). Validates vertex bounds, rejects negative sizes and self-loops, and prevents duplicate edges via `hasEdge()`. |
| **MazeGrid** | `core/include/maze/MazeGrid.hpp`, `core/src/MazeGrid.cpp` | Maps 2D cell coordinates `(row, column)` to `row * columns + column` (sizes `1..50`). `openPassage()` enforces Manhattan distance `== 1` between adjacent cells; `allWalls()` enumerates all interior candidate walls. |
| **Custom Stack & Queue** | `core/include/maze/Stack.hpp`, `core/include/maze/Queue.hpp` | `Stack<T>` provides LIFO `push`, `pop`, `top`, `clear`, and empty-access checks. `Queue<T>` implements a dynamic circular buffer (`head_`, `tail_`, `count_`) starting at capacity `8` and doubling on growth, with `enqueue`, `dequeue`, `front`, and `clear`. |
| **Disjoint Set (Union-Find)** | `core/include/maze/DisjointSet.hpp`, `core/src/DisjointSet.cpp` | Tracks connected cell components using union by rank and iterative path compression, maintaining `setCount()` in near-constant amortized time. |
| **Maze Generator** | `core/include/maze/Shuffle.hpp`, `core/include/maze/MazeGenerator.hpp`, `core/src/MazeGenerator.cpp` | Seeded `std::mt19937` + Fisher-Yates shuffle over `allWalls()`, followed by randomized Kruskal's algorithm using `DisjointSet` to carve a spanning tree with `V - 1` passages for `V` cells. |
| **Maze Solver (DFS & BFS)** | `core/include/maze/MazeSolver.hpp`, `core/src/MazeSolver.cpp` | Shared `search()` template parameterized with `StackFrontier` (iterative DFS) or `QueueFrontier` (BFS). Tracks `visited`, `parent` links for `reconstructPath()`, `explored` order, and `maxFrontier`. BFS finds a shortest path in unweighted grids. |
| **Validator** | `core/include/maze/Validation.hpp`, `core/src/Validation.cpp` | Verifies three invariants over `MazeGrid`: full connectivity (`setCount() == 1`), acyclicity (no loops detected by `DisjointSet`), and exact passage count (`cellCount() - 1`). |
| **ASCII Renderer & CLI Demo** | `core/include/maze/AsciiMaze.hpp`, `core/src/AsciiMaze.cpp`, `core/apps/main.cpp` | Renders walls, start (`S`), goal (`G`), and solved path (`.`), and prints validation status plus DFS/BFS exploration and path-length statistics. |

---

## 3. Test Results

All 6 unit test executables and `maze_demo.exe` were compiled with `g++ -std=c++17 -Wall -Wextra -Wpedantic` via `scripts/run_tests.ps1` and passed with zero warnings or errors:

| Test Suite | Coverage Summary | Status |
|---|---|---|
| `test_edge_cases.cpp` | `1x1` and `1x5` grids, `solveDFS`/`solveBFS` on minimal grids, invalid dimension bounds (`0`, `51`) | PASS |
| `test_generation.cpp` | Deterministic seeding and spanning-tree invariants across `1x1`, `1x5`, `5x1`, `5x5`, `10x10`, and `50x50` grids | PASS |
| `test_graph_grid.cpp` | Adjacency list edges, duplicate edge ignoring, coordinate/index conversions, invalid passages | PASS |
| `test_solver.cpp` | BFS shortest path vs. DFS route, path adjacency checks, single-cell start=goal, invalid cell errors | PASS |
| `test_stack_queue.cpp` | LIFO/FIFO ordering, empty exceptions, circular wrap-around, and dynamic buffer growth | PASS |
| `test_validation.cpp` | Valid spanning tree vs. grid containing a cycle | PASS |

**Sample CLI Demo Run (`.\build\maze_demo.exe 10 10 42`):**
- Validation: `valid: every cell is connected and there are no loops`
- DFS explored `77` cells; path length `27` cells
- BFS explored `96` cells; path length `27` cells

---

## 4. Current Challenges & Observations
- **Graph edge deduplication cost:** `Graph::hasEdge()` performs a linear scan over a vertex's neighbor vector; acceptable here because grid cells have degree at most 4, though higher-degree graphs would benefit from a set/hash representation.
- **Standalone benchmark removed during refactor:** Earlier `bench.cpp` / `cli_demo.cpp` prototypes were consolidated into `core/apps/main.cpp`, so systematic runtime/memory benchmarking across grid sizes is not yet included in `main.cpp`.
- **Direct test coverage gaps:** `DisjointSet` and `AsciiMaze::drawMaze()` are currently exercised indirectly or via the CLI demo rather than standalone unit tests, and disconnected-grid solver/validator paths are not yet tested directly.
- **Documentation alignment:** Updated `README.md` to match `AsciiMaze.cpp`, which outputs plain `.` path markers rather than ANSI color escape sequences.

---

## 5. Remaining Work (Next Phase)
- Add performance benchmarking (timing and `maxFrontier` comparison for DFS vs. BFS and Kruskal generation across sizes `5x5` to `50x50`).
- Expose the C++ core via WebAssembly (or bindings) for interactive browser visualization.
- Build the frontend UI to visualize step-by-step maze generation (`openedInOrder`) and search exploration (`explored`).
