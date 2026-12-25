/* cf-test
purpose = "Sliding windows require forward traversal, even for a width of one."
clauses = ["range.slide.overview", "range.slide.view", "range.slide.iterator"]
mode = "diagnose"
code = "E.overload.none"
years = [23, 26]
reference_requires = { __cpp_lib_ranges_slide = 202202 }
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
auto bad = std::views::slide(Stream{}, 1); // cf-fail
