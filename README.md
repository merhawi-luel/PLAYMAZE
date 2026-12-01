# Maze Generator and Solver - Phase 2 Core

This is a small, command-line version of the project for the Phase 2 course check. It generates a maze, checks that it is valid, and finds a route through it. It uses C++17 and CMake. There is no website, server, database, or WebAssembly build in this Phase 2 version.

## What the program does

1. It makes a graph: each maze cell is a graph point, and each open passage is a connection between two points.
2. It shuffles possible passages and uses Kruskal's algorithm with a Disjoint Set to open passages without making loops.
3. It searches the maze with DFS (using a stack) and BFS (using a queue).
4. It prints the maze and the number of cells each search visited.

The project accepts sizes from 1 to 50 in the C++ core so that small boundary cases can be tested. The proposal's regular example range is 5 to 50. The included demo defaults to 10 by 10.

## Install the tools

For the shortest Windows setup, install:

- A C++17 compiler. If you already have MinGW, the command is `g++`. Another Windows choice is Visual Studio Build Tools with **Desktop development with C++** selected.
- Git for the team repository.

For the optional CMake commands below, install CMake 3.16 or newer. You do not need Node.js or a browser for this version.

## Build and run on Windows

Open PowerShell in this project's folder. If you have MinGW's `g++`, the easiest way to build every test and the demo is:

```powershell
powershell -ExecutionPolicy Bypass -File scripts/run_tests.ps1
```

The script prints a `PASS` line for each test and builds the demo. Then run a repeatable 10 by 10 example:

```powershell
.\build\maze_demo.exe 10 10 42
```

With Visual Studio CMake the executable may instead be at `build\Debug\maze_demo.exe`.

If you use Visual Studio's C++ compiler instead of MinGW, build with CMake:

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Arguments are `rows columns seed`. The seed is optional; the same seed gives the same maze on the same C++ library.

## Build and run on Linux or macOS

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/maze_demo 10 10 42
```

## What the tests check

The tests are small programs that check one part of the project at a time:

- `test_graph_grid`: cell numbering, neighboring cells, edges, and invalid coordinates.
- `test_stack_queue`: last-in-first-out stack, first-in-first-out queue, queue wrap-around and growth, and empty cases.
- `test_generation`: maze sizes, repeatable seeds, exactly one fewer passage than cells, connectivity, and no loops.
- `test_solver`: BFS's shortest route on a maze with two possible routes, DFS and BFS paths, and invalid input.
- `test_validation`: a valid tree maze and a maze with a loop.
- `test_edge_cases`: one cell, one row, invalid dimensions, and start equals goal.
- `test_ascii_maze`: the printed maze puts cell rows and wall rows on separate lines.

## Beginner glossary

- **Cell:** one square in the maze.
- **Graph:** a way to store cells and which cells have a passage between them.
- **Passage:** an open connection between neighboring cells.
- **Stack:** a pile; the newest item is removed first. DFS uses this.
- **Queue:** a line; the oldest item is removed first. BFS uses this.
- **Disjoint Set:** a structure that answers whether two cells are already connected. Kruskal uses it to avoid loops.
- **Seed:** a number that starts the random generator. Reusing it makes a repeatable example.

## Team workflow

Use [the Phase 2 push plan](docs/PUSH_PLAN.md) to see each person's files and the order to push them. The current status is in [the progress report](docs/PHASE2_PROGRESS.md); replace its pending test note with the team's real results after running the suite. The Git history should show each person's real work; each member should read, explain, and make their own contribution to the files they commit.
