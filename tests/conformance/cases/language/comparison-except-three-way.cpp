/* cf-test
purpose = "A defaulted scalar spaceship keeps its written noexcept(false)."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct X {
  int u;
  auto operator<=>(const X &) const noexcept(false) = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x <=> y) ? 42 : 1;
}
