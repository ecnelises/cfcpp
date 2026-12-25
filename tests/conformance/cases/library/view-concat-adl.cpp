/* cf-test
purpose = "Use iterator move and swap customizations for two segments with the same iterator type."
clauses = ["range.concat.overview", "range.concat.view", "range.concat.iterator"]
mode = "run"
result = 42
hosted = true
years = [26]
reference_requires = { __cpp_lib_ranges_concat = 202403 }
*/
#include <ranges>
struct It {
  using value_type = int;
  using difference_type = long;
  using iterator_category = std::forward_iterator_tag;
  int* p = nullptr;
  int& operator*() const { return *p; }
  It& operator++() { ++p; return *this; }
  It operator++(int) { auto old = *this; ++*this; return old; }
  bool operator==(const It&) const = default;
  static inline int swaps = 0;
  friend void iter_swap(It x, It y) noexcept { ++swaps; std::swap(*x, *y); }
  friend int iter_move(It i) noexcept { return *i + 1; }
};
int main() {
  int a[]{20}, b[]{21};
  auto x = std::ranges::subrange(It{a}, It{a+1});
  auto y = std::ranges::subrange(It{b}, It{b+1});
  auto v = std::views::concat(x, y);
  auto i = v.begin();
  auto j = i++;
  std::ranges::iter_swap(i, j);
  static_assert(noexcept(std::ranges::iter_move(i)));
  if (It::swaps != 1 || a[0] != 21 || b[0] != 20) return 1;
  return std::ranges::iter_move(i) + *j;
}
