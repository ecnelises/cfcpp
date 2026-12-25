/* cf-test
purpose = "The forward trailing iterator can reach the sentinel before the first complete window exists."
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
  int a[]{42};
  int steps = 0;
  auto v = std::ranges::subrange(It{a,&steps}, It{a+1,&steps}) | std::views::slide(8);
  return v.begin() == v.end() && steps == 1 ? 42 : 0;
}
