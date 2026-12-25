/* cf-test
purpose = "A sized non-common sentinel measures distance from the trailing iterator, including the first and last window."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator", "range.slide.sentinel"]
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
struct Stop {
  int *p;
  friend bool operator==(It i, Stop s) { return i.p == s.p; }
  friend long operator-(It i, Stop s) { return i.p - s.p; }
  friend long operator-(Stop s, It i) { return s.p - i.p; }
};
int main() {
  int data[]{20, 9, 22};
  int steps = 0;
  auto src = std::ranges::subrange(It{data, &steps}, Stop{data+3});
  auto v = src | std::views::slide(2);
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto i = v.begin();
  if (v.end() - i != 2 || i - v.end() != -2) return 1;
  auto first = *i++;
  auto last = *i++;
  if (i != v.end() || v.end() - i != 0) return 2;
  return *first.begin() + *std::ranges::next(last.begin());
}
