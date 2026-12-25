/* cf-test
purpose = "Reading an exhausted input group violates the inner iterator precondition."
clauses = ["range.chunk.overview", "range.chunk.view.input", "range.chunk.outer.iter", "range.chunk.inner.iter", "range.chunk.outer.value"]
mode = "vm-ub"
code = "E.vm.ub.precondition"
years = [23, 26]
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
  auto v = Stream{} | std::views::chunk(1);
  auto i = (*v.begin()).begin();
  ++i;
  return *i; // cf-fail
}
