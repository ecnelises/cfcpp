/* cf-test
purpose = "Decrement a non-random-access iterator until it meets the bound"
clauses = ["range.iter.op.advance"]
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
  int a[] = {42, 4, 5};
  Cursor i{a + 3};
  auto r = std::ranges::advance(i, -4, Cursor{a});
  return r == -1 && i.p == a ? *i : 0;
}
