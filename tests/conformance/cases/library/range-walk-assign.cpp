/* cf-test
purpose = "Reach an assignable bound directly without calling increment or decrement"
clauses = ["range.iter.op.advance"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int moves = 0, swaps = 0, steps = 0;
struct Cursor {
  using difference_type = std::ptrdiff_t;
  using value_type = int;
  using pointer = int *;
  using reference = int &;
  using iterator_category = std::bidirectional_iterator_tag;
  int *p{};
  int &operator*() const noexcept { return *p; }
  int *operator->() const noexcept { return p; }
  Cursor &operator++() noexcept {
    ++steps;
    ++p;
    return *this;
  }
  Cursor operator++(int) {
    auto tmp = *this;
    ++p;
    return tmp;
  }
  Cursor &operator--() noexcept {
    ++steps;
    --p;
    return *this;
  }
  Cursor operator--(int) {
    auto tmp = *this;
    --p;
    return tmp;
  }
  bool operator==(const Cursor &) const = default;
  friend int iter_move(Cursor c) noexcept {
    ++moves;
    return *c;
  }
  friend void iter_swap(Cursor a, Cursor b) noexcept {
    ++swaps;
    int t = *a;
    *a = *b;
    *b = t;
  }
};
int main() {
  int a[] = {0, 0, 42};
  Cursor i{a};
  std::ranges::advance(i, Cursor{a + 2});
  return steps == 0 ? *i : 0;
}
