/* cf-test
purpose = "Infer non-throwing equality independently of a potentially throwing spaceship."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct Y {
  int a;
  bool operator==(const Y &) const noexcept { return true; }
  auto operator<=>(const Y &) const { return 0 <=> 0; }
};
struct X {
  Y u;
  auto operator<=>(const X &) const = default;
};
int main() {
  X x{}, y{};
  return noexcept(x == y) ? 42 : 1;
}
