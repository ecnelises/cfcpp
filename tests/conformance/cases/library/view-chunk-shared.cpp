/* cf-test
purpose = "Read the shared inner cursor twice, then finish the last group before incrementing its outer iterator."
clauses = ["range.chunk.overview", "range.chunk.view.input", "range.chunk.outer.iter", "range.chunk.inner.iter", "range.chunk.outer.value"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_chunk = 202202 }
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
  auto v = Stream{} | std::views::chunk(3);
  auto i = v.begin();
  auto group = *i;
  auto j = group.begin();
  static_assert(!std::copyable<decltype(j)>);
  if (group.size() != 3 || group.end() - j != 3) return 1;
  int first = *j;
  j++;
  if (group.size() != 2 || *group.begin() != 1 || j - group.end() != -2) return 2;
  ++i;
  auto tail = *i;
  if (tail.size() != 2 || v.end() - i != 1) return 3;
  auto n = tail.begin();
  ++n;
  int last = *n;
  ++n;
  if (n != tail.end() || i == v.end() || v.end() - i != 1) return 4;
  ++i;
  return i == v.end() && v.end() - i == 0 ? first + last : 5;
}
