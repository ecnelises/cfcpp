/* cf-test
purpose = "Infer a potentially throwing equality independently of a non-throwing spaceship."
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
  auto operator<=>(const X &) const = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x == y) ? 42 : 1;
}
