/* cf-test
purpose = "An unsized bidirectional common base exposes a sentinel and still permits reversing the traversed final step."
clauses = ["range.stride.overview", "range.stride.view", "range.stride.iterator"]
mode = "run"
result = 42
hosted = true
years = [23, 26]
reference_requires = { __cpp_lib_ranges_stride = 202207 }
*/
#include <ranges>
struct It {
  using value_type = int;
  using difference_type = long;
  using iterator_category = std::bidirectional_iterator_tag;
  int *p = nullptr;
  int &operator*() const { return *p; }
  It &operator++() { ++p; return *this; }
  It operator++(int) { auto x = *this; ++*this; return x; }
  It &operator--() { --p; return *this; }
  It operator--(int) { auto x = *this; --*this; return x; }
  bool operator==(const It &) const = default;
};
int main() {
  int a[]{10, 8, 42};
  auto r = std::ranges::subrange(It{a}, It{a + 3});
  auto v = r | std::views::stride(2);
  static_assert(std::ranges::bidirectional_range<decltype(v)>);
  static_assert(!std::ranges::common_range<decltype(v)>);
  auto it = v.begin();
  while (it != v.end()) ++it;
  return *--it;
}
