/* cf-test
purpose = "Route customization through the wrapped bidirectional iterator"
clauses = ["move.iter.nonmember","move.iter.elem"]
mode = "run"
result = 42
hosted = true
*/
#include <iterator>
int moves = 0, swaps = 0;
struct Cursor {
  using difference_type = std::ptrdiff_t;
  using value_type = int;
  using pointer = int *;
  using reference = int &;
  using iterator_category = std::bidirectional_iterator_tag;
  int *p{};
  constexpr int &operator*() const noexcept { return *p; }
  constexpr int *operator->() const noexcept { return p; }
  constexpr Cursor &operator++() noexcept {
    ++p;
    return *this;
  }
  constexpr Cursor operator++(int) {
    auto tmp = *this;
    ++p;
    return tmp;
  }
  constexpr Cursor &operator--() noexcept {
    --p;
    return *this;
  }
  constexpr Cursor operator--(int) {
    auto tmp = *this;
    --p;
    return tmp;
  }
  constexpr bool operator==(const Cursor &) const = default;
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
  int a[] = {20, 22};
  std::move_iterator x(Cursor{a});
  auto y = x;
  ++y;
  std::ranges::iter_swap(x, y);
  auto i = std::ranges::iter_move(x);
  auto j = *y;
  return moves == 2 && swaps == 1 && a[0] == 22 ? i + j : 0;
}
