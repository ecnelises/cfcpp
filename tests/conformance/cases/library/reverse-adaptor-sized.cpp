/* cf-test
purpose = "Propagate an opt-out of constant time distance to reverse iterators"
clauses = ["reverse.iterators","iterator.concept.sizedsentinel"]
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
constexpr std::ptrdiff_t operator-(Cursor a, Cursor b) { return a.p - b.p; }
template <>
inline constexpr bool std::disable_sized_sentinel_for<Cursor, Cursor> = true;
using R = std::reverse_iterator<Cursor>;
static_assert(!std::sized_sentinel_for<Cursor, Cursor>);
static_assert(!std::sized_sentinel_for<R, R>);
int main() { return 42; }
