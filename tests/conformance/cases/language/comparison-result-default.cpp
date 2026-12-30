/* cf-test
purpose = "A single integral subobject yields strong ordering at compile time."
clauses = ["class.spaceship", "expr.const"]
mode = "run"
result = 42
*/
#include <compare>
struct A {
  int v;
  auto operator<=>(const A &) const = default;
};
static_assert((A{20} <=> A{22}) == std::strong_ordering::less);
int main() { return 42; }
