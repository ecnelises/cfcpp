/* cf-test
purpose = "An outer increment skips the remainder even when the current group was never dereferenced."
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
  auto v = Stream{} | std::views::chunk(2);
  static_assert(!std::ranges::forward_range<decltype(v)>);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  static_assert(!std::ranges::range<const decltype(v)>);
  auto i = v.begin();
  static_assert(!std::copyable<decltype(i)>);
  if (v.size() != 3 || v.end() - i != 3) return 1;
  i++;
  if (i - v.end() != -2) return 2;
  ++i;
  auto last = *i;
  return last.size() == 1 ? *last.begin() + 20 : 3;
}
