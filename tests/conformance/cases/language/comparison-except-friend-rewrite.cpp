/* cf-test
purpose = "Retain the written exception condition through implicit friend equality and inequality rewriting."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct X {
  int u;
  friend auto operator<=>(const X &, const X &) noexcept(false) = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x != y) ? 42 : 1;
}
