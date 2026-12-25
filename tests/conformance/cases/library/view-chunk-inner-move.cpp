/* cf-test
purpose = "Forward iter_move and iter_swap to two independent input cursors."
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
  auto a = Stream{} | std::views::chunk(2);
  auto b = Stream{} | std::views::chunk(2);
  auto i = (*a.begin()).begin();
  auto j = (*b.begin()).begin();
  *j = 22;
  std::ranges::iter_swap(i, j);
  static_assert(std::same_as<decltype(std::ranges::iter_move(i)), int &&>);
  return *i == 22 ? std::ranges::iter_move(i) + *j : 1;
}
