#pragma once

#include <stdexcept>
#include <vector>

namespace maze {

// Last in, first out: remove the item that was added most recently.
template <typename T>
class Stack {
 public:
  void push(const T& value) { items_.push_back(value); }

  void pop() {
    if (items_.empty()) {
      throw std::out_of_range("Cannot pop an empty stack");
    }
    items_.pop_back();
  }

  T& top() {
    if (items_.empty()) {
      throw std::out_of_range("Cannot read the top of an empty stack");
    }
    return items_.back();
  }

  const T& top() const {
    if (items_.empty()) {
      throw std::out_of_range("Cannot read the top of an empty stack");
    }
    return items_.back();
  }

  bool empty() const { return items_.empty(); }
  int size() const { return static_cast<int>(items_.size()); }
  void clear() { items_.clear(); }

 private:
  std::vector<T> items_;
};

}  // namespace maze
