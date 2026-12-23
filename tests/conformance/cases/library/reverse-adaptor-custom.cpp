/* cf-test
purpose = "Dispatch move and swap to custom bidirectional iterator friends with one decrement"
clauses = ["reverse.iter.nonmember","reverse.iter.elem"]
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
using R = std::reverse_iterator<Cursor>;
static_assert(std::bidirectional_iterator<R>);
static_assert(!std::random_access_iterator<R>);
static_assert(std::same_as<std::iter_rvalue_reference_t<R>, int>);
int main() {
  int a[] = {42, 4};
  R i(Cursor{a + 2});
  R j(Cursor{a + 1});
  std::ranges::iter_swap(i, j);
  auto n = std::ranges::iter_move(i);
  return i.operator->() == a + 1 && a[0] == 4 && moves == 1 && swaps == 1 ? n
                                                                          : 0;
}
