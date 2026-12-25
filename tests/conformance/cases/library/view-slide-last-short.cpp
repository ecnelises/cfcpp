/* cf-test
purpose = "An oversized window on a bidirectional common base stops the backward search at the beginning."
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
  int data[]{20, 22};
  int steps = 0;
  auto base = std::ranges::subrange(It{data,&steps}, It{data+2,&steps});
  auto v = base | std::views::slide(5);
  auto stop = v.end();
  if (steps != 2 || v.end() != stop || steps != 2) return 1;
  return v.begin() == stop ? 42 : 2;
}
