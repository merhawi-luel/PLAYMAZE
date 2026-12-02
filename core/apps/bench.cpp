#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "maze/KruskalGenerator.hpp"
#include "maze/Solvers.hpp"

namespace {

long long medianOf(std::vector<long long>& samples) {
  std::sort(samples.begin(), samples.end());
  const std::size_t n = samples.size();
  if (n % 2 == 1) {
    return samples[n / 2];
  }
  return (samples[n / 2 - 1] + samples[n / 2]) / 2;
}

struct SummaryAcc {
  double exploredSum = 0.0;
  double pathSum = 0.0;
  double frontierSum = 0.0;
  double timeSum = 0.0;
  int count = 0;
};

}  // namespace

int main() {
  const std::vector<int> sizes = {10, 20, 30, 40, 50};
  constexpr int kNumSeeds = 20;
  constexpr int kRepeats = 50;

  std::cout << "size,seed,algo,exploredCount,pathLength,maxFrontier,timeMicros\n";

  std::vector<SummaryAcc> dfsSummary(sizes.size());
  std::vector<SummaryAcc> bfsSummary(sizes.size());

  for (std::size_t si = 0; si < sizes.size(); ++si) {
    const int size = sizes[si];
    for (int seed = 1; seed <= kNumSeeds; ++seed) {
      const maze::GenerationResult gen =
          maze::generateMazeKruskal(size, size, static_cast<unsigned int>(seed));
      const int start = 0;
      const int goal = gen.grid.cellCount() - 1;

      // Benchmark DFS
      maze::SolveResult dfsFirst;
      std::vector<long long> dfsTimes;
      dfsTimes.reserve(kRepeats);
      for (int r = 0; r < kRepeats; ++r) {
        const maze::SolveResult res = maze::solveDFS(gen.grid, start, goal);
        if (r == 0) {
          dfsFirst = res;
        }
        dfsTimes.push_back(res.timeMicros);
      }
      const long long dfsMedian = medianOf(dfsTimes);

      std::cout << size << ',' << seed << ",dfs," << dfsFirst.exploredCount << ','
                << dfsFirst.pathLength << ',' << dfsFirst.maxFrontier << ',' << dfsMedian << '\n';

      dfsSummary[si].exploredSum += dfsFirst.exploredCount;
      dfsSummary[si].pathSum += dfsFirst.pathLength;
      dfsSummary[si].frontierSum += dfsFirst.maxFrontier;
      dfsSummary[si].timeSum += static_cast<double>(dfsMedian);
      ++dfsSummary[si].count;

      // Benchmark BFS
      maze::SolveResult bfsFirst;
      std::vector<long long> bfsTimes;
      bfsTimes.reserve(kRepeats);
      for (int r = 0; r < kRepeats; ++r) {
        const maze::SolveResult res = maze::solveBFS(gen.grid, start, goal);
        if (r == 0) {
          bfsFirst = res;
        }
        bfsTimes.push_back(res.timeMicros);
      }
      const long long bfsMedian = medianOf(bfsTimes);

      std::cout << size << ',' << seed << ",bfs," << bfsFirst.exploredCount << ','
                << bfsFirst.pathLength << ',' << bfsFirst.maxFrontier << ',' << bfsMedian << '\n';

      bfsSummary[si].exploredSum += bfsFirst.exploredCount;
      bfsSummary[si].pathSum += bfsFirst.pathLength;
      bfsSummary[si].frontierSum += bfsFirst.maxFrontier;
      bfsSummary[si].timeSum += static_cast<double>(bfsMedian);
      ++bfsSummary[si].count;
    }
  }

  std::cout << "\n--- Averaged Summary (20 seeds, median of 50 solves each) ---\n";
  std::cout << std::fixed << std::setprecision(2);
  std::cout << "Size | Algo | Avg Explored | Avg Path | Avg Max Frontier | Avg Median Time (us)\n";
  for (std::size_t si = 0; si < sizes.size(); ++si) {
    const int size = sizes[si];
    const auto& d = dfsSummary[si];
    const auto& b = bfsSummary[si];
    std::cout << size << "x" << size << " | DFS | " << (d.exploredSum / d.count) << " | "
              << (d.pathSum / d.count) << " | " << (d.frontierSum / d.count) << " | "
              << (d.timeSum / d.count) << '\n';
    std::cout << size << "x" << size << " | BFS | " << (b.exploredSum / b.count) << " | "
              << (b.pathSum / b.count) << " | " << (b.frontierSum / b.count) << " | "
              << (b.timeSum / b.count) << '\n';
  }

  return 0;
}
