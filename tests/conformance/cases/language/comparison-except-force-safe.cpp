/* cf-test
purpose = "Retain an explicit non-throwing specification over a throwing member comparison."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct Y {
  int a;
  bool operator==(const Y &) const { return true; }
  auto operator<=>(const Y &) const noexcept { return 0 <=> 0; }
};
struct X {
  Y u;
  bool operator==(const X &) const noexcept(true) = default;
};
int main() {
  X x{}, y{};
  return noexcept(x == y) ? 42 : 1;
}
