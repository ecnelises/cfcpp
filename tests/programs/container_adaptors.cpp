#include <cstdio>
#include <deque>
#include <functional>
#include <queue>
#include <stack>
#include <vector>

namespace {
unsigned seed = 4861;
unsigned next() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}

template <class Container, class Compare>
struct CheckedHeap : std::priority_queue<int, Container, Compare> {
  bool valid() const {
    for (std::size_t i = 1; i < this->c.size(); ++i)
      if (this->comp(this->c[(i - 1) / 2], this->c[i]))
        return false;
    return true;
  }
};

// The queue oracle shifts a contiguous array. The extrema oracles use
// frequency tables, never iterators, comparisons or a second heap.
struct Model {
  int fifo[256]{}, lifo[256]{};
  int high[64]{}, low[64]{};
  int length = 0;

  int maximum() const {
    for (int i = 63; i >= 0; --i)
      if (high[i])
        return i;
    return -1;
  }
  int minimum() const {
    for (int i = 0; i < 64; ++i)
      if (low[i])
        return i;
    return -1;
  }
  void add(int x) {
    fifo[length] = lifo[length] = x;
    ++length;
    ++high[x];
    ++low[x];
  }
  void remove() {
    --high[maximum()];
    --low[minimum()];
    --length;
    for (int i = 0; i < length; ++i)
      fifo[i] = fifo[i + 1];
  }
};
struct State {
  Model model;
  std::queue<int> fifo;
  std::stack<int, std::vector<int>> lifo;
  CheckedHeap<std::vector<int>, std::less<int>> high;
  CheckedHeap<std::deque<int>, std::greater<int>> low;

  void step() {
    if (!model.length || (model.length < 256 && (next() & 1))) {
      int x = int(next() % 64);
      model.add(x);
      if (next() & 1) {
        fifo.push(x);
        lifo.emplace(x);
        high.push(x);
        low.emplace(x);
      } else {
        fifo.emplace(x);
        lifo.push(x);
        high.emplace(x);
        low.push(x);
      }
    } else {
      model.remove();
      fifo.pop();
      lifo.pop();
      high.pop();
      low.pop();
    }
  }
  bool valid() const {
    auto n = static_cast<std::size_t>(model.length);
    if (fifo.size() != n || lifo.size() != n || high.size() != n ||
        low.size() != n)
      return false;
    if (fifo.empty() != !n || lifo.empty() != !n || high.empty() != !n ||
        low.empty() != !n)
      return false;
    if (!n)
      return true;
    return fifo.front() == model.fifo[0] && fifo.back() == model.fifo[n - 1] &&
           lifo.top() == model.lifo[n - 1] && high.top() == model.maximum() &&
           low.top() == model.minimum() && high.valid() && low.valid();
  }
};
} // namespace
int main() {
  State state;
  for (int i = 0; i < 16384; ++i) {
    state.step();
    if (!state.valid()) {
      std::printf("mismatch after step %d\n", i + 1);
      return 1;
    }
  }
  std::puts("16384 adaptor transitions");
}
