/* cf-test
purpose = "Testing a field boundary must stop at the last matched element of a multi-element pattern."
clauses = ["range.lazy.split.overview", "range.lazy.split.view", "range.lazy.split.outer", "range.lazy.split.inner"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
*/
#include <ranges>
struct It {
  using value_type = int;
  using difference_type = long;
  using iterator_category = std::forward_iterator_tag;
  int *p = nullptr;
  int *steps = nullptr;
  int &operator*() const { return *p; }
  It &operator++() { ++p; ++*steps; return *this; }
  It operator++(int) { auto x = *this; ++*this; return x; }
  bool operator==(const It &other) const { return p == other.p; }
};
int main() {
  int a[]{1, 2, 42};
  int p[]{1, 2};
  int steps = 0;
  auto r = std::ranges::subrange(It{a, &steps}, It{a+3, &steps});
  auto v = std::views::lazy_split(r, p);
  auto i = v.begin();
  auto g = *i;
  if (steps || g.begin() != g.end() || steps != 1) return 1;
  ++i;
  return *(*i).begin();
}
