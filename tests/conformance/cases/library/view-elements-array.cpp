/* cf-test
purpose = "A range of arrays projects the chosen column in a constant expression."
clauses = ["range.elements.overview", "range.elements.view", "range.elements.iterator"]
mode = "constexpr"
*/
#include <ranges>
#include <array>
constexpr int f() {
  std::array<int, 3> a[]{{1, 20, 2}, {2, 21, 3}};
  const auto v = a | std::views::elements<1>;
  ++v[1];
  return v.size() == 2 ? v[0] + a[1][1] : 0;
}
static_assert(f() == 42);
