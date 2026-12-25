/* cf-test
purpose = "A copied view must recompute the cached trailing iterator inside the new base."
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
struct Source : std::ranges::view_interface<Source> {
  int data[3] = {42, 9, 1};
  int steps = 0;
  It begin() { return {data, &steps}; }
  It end() { return {data + 3, &steps}; }
};
int main() {
  auto v = Source{} | std::views::slide(3);
  auto first = v.begin();
  auto copy = v;
  auto i = copy.begin();
  if (v.base().steps != 2 || copy.base().steps != 4) return 2;
  int &n = *(*first).begin();
  n = 0;
  int saved = *(*i).begin();
  ++i;
  return i == copy.end() && copy.base().steps == 6 && v.base().steps == 2 ? saved : 1;
}
