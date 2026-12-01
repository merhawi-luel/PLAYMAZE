# Maze Generator and Solver - Phase 2

## Project overview

This project is a C++17 command-line implementation of the core maze data structures and algorithms. It generates a rectangular maze, validates its structure, finds a route from the upper-left cell to the lower-right cell, and prints the result as text.

The Phase 2 scope is the algorithmic core and its unit tests. The project does not include the later web interface or WebAssembly integration.

## Implementation

- **Maze representation:** A rectangular grid maps each cell to a graph vertex. Open passages are edges in an adjacency-list graph.
- **Generation:** The program shuffles possible walls with Fisher-Yates and applies randomized Kruskal's algorithm. A custom Disjoint Set structure prevents cycles. A completed maze has `V - 1` passages for `V` cells.
- **Search:** Iterative depth-first search (DFS) uses the custom stack. Breadth-first search (BFS) uses the custom circular-buffer queue. Parent links reconstruct the route; BFS finds a shortest route in an unweighted graph.
- **Validation:** The validator checks that all cells are connected, no cycle exists, and the passage count is correct.
- **Display:** The command-line demo marks the start as `S`, the goal as `G`, and the BFS route with green dots (`.`) in ANSI-compatible terminals. Each path cell resets its color before the next maze character.

The core accepts dimensions from 1 to 50 to support boundary tests. The proposal's normal maze range is 5 to 50. The default demo uses a 10 by 10 maze and seed 42.

## Requirements

- A C++17 compiler.
- For the included CMake workflow: CMake 3.16 or newer.
- On Windows, `scripts/run_tests.ps1` uses MinGW `g++`.

## Build and test on Windows

From PowerShell in the project directory, compile the unit tests and command-line demo with MinGW:

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\run_tests.ps1
```

The script prints `PASS` for each successful test and builds `build\maze_demo.exe`. Run the demo with:

```powershell
.\build\maze_demo.exe 10 10 42
```

To use CMake with Visual Studio's C++ compiler instead:

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Depending on the CMake generator, the executable is `build\Debug\maze_demo.exe` or `build\maze_demo.exe`.

## Build and test on Linux or macOS

With CMake and a C++17 compiler installed:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/maze_demo 10 10 42
```

The demo accepts `rows columns seed`. Reusing the same seed reproduces the same generated maze on the same standard library implementation.

## Unit tests

The test suite covers:

- Graph edges, duplicate edges, cell indexing, and invalid coordinates.
- Stack and queue order, empty cases, queue wrap-around, and queue growth.
- Maze generation across small, one-dimensional, and 50 by 50 grids; repeatable seeds; connectivity; and passage counts.
- BFS shortest-path behavior, DFS/BFS routes, and invalid start or goal cells.
- Maze validation for connected, acyclic grids and a grid containing a loop.
- Boundary cases such as a one-cell maze and invalid dimensions.
- ASCII rendering of cell rows and wall rows.
