/* cf-test
purpose = "Do not infer a stronger implicit equality when the spaceship has a constant false condition."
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
  auto operator<=>(const X &) const noexcept(sizeof(int) == 1) = default;
};
int main() {
  X x{}, y{};
  return !noexcept(x == y) ? 42 : 1;
}
