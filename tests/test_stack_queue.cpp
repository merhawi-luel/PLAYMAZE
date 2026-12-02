#include <stdexcept>

#include "TestSupport.hpp"
#include "maze/Queue.hpp"
#include "maze/Stack.hpp"

int main() {
  maze::Stack<int> stack;
  CHECK(stack.empty());
  CHECK_THROWS(stack.pop(), std::out_of_range);
  stack.push(10);
  stack.push(20);
  CHECK(stack.top() == 20);
  stack.pop();
  CHECK(stack.top() == 10);

  maze::Queue<int> queue;
  CHECK_THROWS(queue.front(), std::out_of_range);
  CHECK_THROWS(queue.dequeue(), std::out_of_range);
  for (int value = 0; value < 6; ++value) queue.enqueue(value);
  for (int value = 0; value < 4; ++value) {
    CHECK(queue.front() == value);
    queue.dequeue();
  }
  // These additions wrap around the end, then grow the circular buffer.
  for (int value = 6; value < 20; ++value) queue.enqueue(value);
  CHECK(queue.size() == 16);
  for (int value = 4; value < 20; ++value) {
    CHECK(queue.front() == value);
    queue.dequeue();
  }
  CHECK(queue.empty());
  return 0;
}
