/* cf-test
purpose = "Cache the first window's trailing iterator once and advance both positions on a forward-only range."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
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
  int data[]{20, 4, 6, 22};
  int steps = 0;
  auto input = std::ranges::subrange(It{data,&steps}, It{data+4,&steps});
  auto v = input | std::views::slide(3);
  static_assert(std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::range<const decltype(v)>);
  auto i = v.begin();
  if (steps != 2 || v.begin() != i || steps != 2) return 1;
  auto first = *i++;
  auto second = *i++;
  if (i != v.end() || steps != 6) return 2;
  return *first.begin() + *std::ranges::next(second.begin(), 2);
}
