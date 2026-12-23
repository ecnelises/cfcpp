/* cf-test
purpose = "Delegate move and swap to the underlying iterator and retain counts"
clauses = ["counted.iter.cust"]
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
using C = std::counted_iterator<Cursor>;
static_assert(std::bidirectional_iterator<C>);
int main() {
  int a[] = {41, 1};
  C i(Cursor{a}, 2);
  auto j = i;
  ++j;
  std::ranges::iter_swap(i, j);
  auto n = std::ranges::iter_move(j);
  return swaps == 1 && moves == 1 && i.count() == 2 && j.count() == 1 ? n + *i
                                                                      : 0;
}
