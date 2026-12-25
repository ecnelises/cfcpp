/* cf-test
purpose = "Use a sentinel for a sized common single-pass range starting in C++26."
clauses = ["range.enumerate.overview", "range.enumerate.view", "range.enumerate.iterator", "range.enumerate.sentinel"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_enumerate = 202302 }
[cxx26]
result = 26
*/
#include <ranges>
struct Cursor {
  using value_type = int;
  using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  int *p = nullptr;
  int &operator*() const { return *p; }
  Cursor &operator++() { ++p; return *this; }
  void operator++(int) { ++*this; }
  bool operator==(const Cursor &) const = default;
  friend long operator-(Cursor a, Cursor b) { return a.p - b.p; }
};
struct Stream : std::ranges::view_interface<Stream> {
  int values[5] = {20, 1, 0, 2, 22};
  Cursor begin() { return {values}; }
  Cursor end() { return {values + 5}; }
  unsigned size() const { return 5; }
};
int main() {
  auto v = std::views::enumerate(Stream{});
  auto i = v.begin();
  auto j = i;
  if (i - j != 0 || !(++i > j) || i - j != 1) return 2;
  for (; i != v.end(); ++i) {}
  if (i.index() != 5) return 3;
  return std::ranges::common_range<decltype(v)> ? 42 : 26;
}
