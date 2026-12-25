/* cf-test
purpose = "Fields become subranges with the underlying contiguous iterator in C++23."
clauses = ["range.split.overview", "range.split.view"]
mode = "run"
result = 42
hosted = true
[cxx20]
result = 20
*/
#include <ranges>
int main() {
  int a[]{1, 2, 3};
  auto v = std::views::split(a, 2);
  using Field = std::ranges::range_reference_t<decltype(v)>;
  static_assert(std::ranges::forward_range<Field>);
  return std::ranges::contiguous_range<Field> ? 42 : 20;
}
