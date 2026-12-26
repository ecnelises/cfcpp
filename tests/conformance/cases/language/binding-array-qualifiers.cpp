/* cf-test
purpose = "Copying a const array drops its source qualification while reference bindings preserve it."
clauses = ["dcl.struct.bind", "dcl.type.decltype"]
mode = "constexpr"
*/
#include <type_traits>
constexpr bool copy() {
  const int original[][2] = {{10, 11}, {19, 23}};
  auto [a, b] = original;
  auto &[x, y] = original;
  const auto [p, q] = a;
  static_assert(std::is_same_v<decltype(a), int[2]>);
  static_assert(std::is_same_v<decltype(y), const int[2]>);
  static_assert(std::is_same_v<decltype(q), const int>);
  a[0] = 9;
  return p == 10 && q == 11 && x[0] == 10 && b[0] + b[1] == 42;
}
static_assert(copy());
