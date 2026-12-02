#pragma once

#include <stdexcept>
#include <vector>

namespace maze {

// First in, first out. The circular layout reuses empty slots at the front.
template <typename T>
class Queue {
 public:
  void enqueue(const T& value) {
    if (count_ == static_cast<int>(items_.size())) {
      grow();
    }
    items_[static_cast<std::size_t>(tail_)] = value;
    tail_ = (tail_ + 1) % static_cast<int>(items_.size());
    ++count_;
  }

  void dequeue() {
    if (empty()) {
      throw std::out_of_range("Cannot remove from an empty queue");
    }
    head_ = (head_ + 1) % static_cast<int>(items_.size());
    --count_;
  }

  T& front() {
    if (empty()) {
      throw std::out_of_range("Cannot read the front of an empty queue");
    }
    return items_[static_cast<std::size_t>(head_)];
  }

  const T& front() const {
    if (empty()) {
      throw std::out_of_range("Cannot read the front of an empty queue");
    }
    return items_[static_cast<std::size_t>(head_)];
  }

  bool empty() const { return count_ == 0; }
  int size() const { return count_; }

  void clear() {
    head_ = 0;
    tail_ = 0;
    count_ = 0;
  }

 private:
  void grow() {
    const int oldCapacity = static_cast<int>(items_.size());
    const int newCapacity = oldCapacity == 0 ? 8 : oldCapacity * 2;
    std::vector<T> larger(static_cast<std::size_t>(newCapacity));
    for (int i = 0; i < count_; ++i) {
      const int oldIndex = (head_ + i) % oldCapacity;
      larger[static_cast<std::size_t>(i)] =
          items_[static_cast<std::size_t>(oldIndex)];
    }
    items_.swap(larger);
    head_ = 0;
    tail_ = count_;
  }

  std::vector<T> items_;
  int head_ = 0;
  int tail_ = 0;
  int count_ = 0;
};

}  // namespace maze
