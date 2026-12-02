#pragma once

#include <cstddef>
#include <random>
#include <vector>

namespace maze {

// Fisher-Yates: for each position, swap with a randomly chosen earlier item.
template <typename T>
void fisherYatesShuffle(std::vector<T>& items, std::mt19937& random) {
  for (std::size_t remaining = items.size(); remaining > 1; --remaining) {
    std::uniform_int_distribution<std::size_t> choose(0, remaining - 1);
    const std::size_t other = choose(random);
    T temporary = items[remaining - 1];
    items[remaining - 1] = items[other];
    items[other] = temporary;
  }
}

}  // namespace maze
