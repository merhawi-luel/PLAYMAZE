#pragma once

#include <vector>

namespace maze {

// Keeps track of groups. Used to avoid loops while opening maze passages.
class DisjointSet {
 public:
  explicit DisjointSet(int itemCount);

  int find(int item);
  bool unite(int first, int second);
  int setCount() const;

 private:
  std::vector<int> parent_;
  std::vector<int> rank_;
  int setCount_;
};

}  // namespace maze
