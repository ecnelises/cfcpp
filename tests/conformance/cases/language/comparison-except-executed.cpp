/* cf-test
purpose = "Execute implicit equality after inspecting the written exception condition of both comparisons."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct X {
  int a;
  auto operator<=>(const X &) const noexcept(false) = default;
};
int main() {
  X a{}, b{};
  return !noexcept(a == b) && !noexcept(a <=> b) && a == b ? 42 : 1;
}
