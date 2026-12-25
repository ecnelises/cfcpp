/* cf-test
purpose = "Cache the adjusted end on an unsized bidirectional common base and start the last window on decrement."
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
  using iterator_category = std::bidirectional_iterator_tag;
  int *p = nullptr;
  int *steps = nullptr;
  int &operator*() const { return *p; }
  It &operator++() { ++p; ++*steps; return *this; }
  It operator++(int) { auto x = *this; ++*this; return x; }
  It &operator--() { --p; ++*steps; return *this; }
  It operator--(int) { auto x = *this; --*this; return x; }
  bool operator==(const It &other) const { return p == other.p; }
};
int main() {
  int data[]{20, 2, 5, 1, 22};
  int steps = 0;
  auto base = std::ranges::subrange(It{data,&steps}, It{data+5,&steps});
  auto v = base | std::views::slide(3);
  static_assert(std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::sized_range<decltype(v)>);
  auto end = v.end();
  if (steps != 2 || v.end() != end || steps != 2) return 1;
  auto last = *--end;
  if (*last.begin() != 5) return 2;
  return *(*v.begin()).begin() + *std::ranges::next(last.begin(), 2);
}
