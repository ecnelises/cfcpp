/* cf-test
purpose = "Forward both iterator customization points to the underlying hidden friends"
clauses = ["common.iter.cust"]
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
struct Last {
  int *p;
  friend bool operator==(Cursor i, Last e) { return i.p == e.p; }
};
int main() {
  using It = std::common_iterator<Cursor, Last>;
  int a[] = {42, 0};
  It i(Cursor{a});
  It j(Cursor{a + 1});
  std::ranges::iter_swap(i, j);
  auto n = std::ranges::iter_move(j);
  return swaps == 1 && moves == 1 ? n : 0;
}
