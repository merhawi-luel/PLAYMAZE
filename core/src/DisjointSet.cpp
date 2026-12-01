#include "maze/DisjointSet.hpp"

#include <stdexcept>
#include <utility>

namespace maze {

DisjointSet::DisjointSet(int itemCount)
    : parent_(static_cast<std::size_t>(itemCount < 0 ? 0 : itemCount)),
      rank_(parent_.size(), 0),
      setCount_(itemCount) {
  if (itemCount < 0) {
    throw std::invalid_argument("Disjoint set size cannot be negative");
  }
  for (int item = 0; item < itemCount; ++item) {
    parent_[static_cast<std::size_t>(item)] = item;
  }
}

int DisjointSet::find(int item) {
  if (item < 0 || item >= static_cast<int>(parent_.size())) {
    throw std::out_of_range("Disjoint set item is outside the set");
  }
  int root = item;
  while (parent_[static_cast<std::size_t>(root)] != root) {
    root = parent_[static_cast<std::size_t>(root)];
  }
  while (parent_[static_cast<std::size_t>(item)] != item) {
    const int next = parent_[static_cast<std::size_t>(item)];
    parent_[static_cast<std::size_t>(item)] = root;
    item = next;
  }
  return root;
}

bool DisjointSet::unite(int first, int second) {
  int firstRoot = find(first);
  int secondRoot = find(second);
  if (firstRoot == secondRoot) {
    return false;
  }
  if (rank_[static_cast<std::size_t>(firstRoot)] <
      rank_[static_cast<std::size_t>(secondRoot)]) {
    std::swap(firstRoot, secondRoot);
  }
  parent_[static_cast<std::size_t>(secondRoot)] = firstRoot;
  if (rank_[static_cast<std::size_t>(firstRoot)] ==
      rank_[static_cast<std::size_t>(secondRoot)]) {
    ++rank_[static_cast<std::size_t>(firstRoot)];
  }
  --setCount_;
  return true;
}

int DisjointSet::setCount() const { return setCount_; }

}  // namespace maze
