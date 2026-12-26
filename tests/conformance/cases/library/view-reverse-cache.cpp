/* cf-test
purpose = "A non-common reverse view caches the located end position but does not propagate the cache on copy"
clauses = ["range.reverse.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Iter {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using iterator_category = std::bidirectional_iterator_tag;
  int *p;
  int *steps;
  int &operator*() const { return *p; }
  Iter &operator++() {
    if (steps)
      ++*steps;
    ++p;
    return *this;
  }
  Iter operator++(int) {
    auto old = *this;
    ++*this;
    return old;
  }
  Iter &operator--() {
    --p;
    return *this;
  }
  Iter operator--(int) {
    auto old = *this;
    --*this;
    return old;
  }
  friend bool operator==(Iter, Iter) = default;
};
struct End {
  int *p;
  friend bool operator==(Iter i, End s) { return i.p == s.p; }
};
struct R : std::ranges::view_base {
  int a[2]{1, 21};
  int *steps = nullptr;
  R() = default;
  explicit R(int &n) : steps(&n) {}
  Iter begin() { return {a, steps}; }
  End end() { return {a + 2}; }
};
int main() {
  int steps = 0;
  auto v = R(steps) | std::views::reverse;
  static_assert(!std::ranges::range<const decltype(v)>);
  int &n = *v.begin();
  int first = steps;
  if (first != 2 || &*v.begin() != &n || steps != first)
    return 1;
  auto other = v;
  int &m = *other.begin();
  return &n != &m ? n + m : 0;
}
