/* cf-test
purpose = "A copyable single-pass iterator retains its post-increment value through common_iterator."
clauses = ["range.common.overview", "range.common.view", "common.iter.nav"]
mode = "run"
result = 42
hosted = true
*/
#include <ranges>
struct Input {
  using value_type = int;
  using difference_type = std::ptrdiff_t;
  using iterator_concept = std::input_iterator_tag;
  int* p;
  int operator*() const { return *p; }
  Input& operator++() { ++p; return *this; }
  void operator++(int) { ++p; }
};
struct Stop {
  int* p;
  friend bool operator==(Input i, Stop s) { return i.p == s.p; }
};
int main() {
  int a[]{20, 22};
  auto view = std::ranges::subrange(Input{a}, Stop{a + 2}) | std::views::common;
  static_assert(std::ranges::input_range<decltype(view)>);
  static_assert(!std::ranges::forward_range<decltype(view)>);
  auto it = view.begin();
  auto first = it++;
  return *first + *it;
}
