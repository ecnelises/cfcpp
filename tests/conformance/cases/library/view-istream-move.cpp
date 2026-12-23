/* cf-test
purpose = "A move-only extractable object is stored directly in the view."
clauses = ["range.istream.overview", "range.istream.iterator", "range.istream.view"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
#include <sstream>
struct Item {
  int n = 0;
  Item() = default;
  Item(const Item &) = delete;
  Item(Item &&) = default;
  Item &operator=(Item &&) = default;
  friend std::istream &operator>>(std::istream &s, Item &v) { return s >> v.n; }
};
int main() {
  std::istringstream s("12 30");
  std::ranges::istream_view<Item> v(s);
  static_assert(!std::ranges::borrowed_range<decltype(v)>);
  static_assert(std::ranges::input_range<decltype(v)>);
  static_assert(!std::ranges::range<const decltype(v)>);
  static_assert(!std::copyable<decltype(v)>);
  int n = 0;
  for (auto &item : v)
    n += item.n;
  return n;
}
