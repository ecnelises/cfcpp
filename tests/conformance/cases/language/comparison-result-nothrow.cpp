/* cf-test
purpose = "A built-in floating-point comparison does not add a throwing operation."
clauses = ["class.spaceship", "except.spec"]
mode = "run"
result = 42
*/
#include <compare>
struct S {
  double x;
  auto operator<=>(const S &) const = default;
};
static_assert(noexcept(S{} <=> S{}));
int main() { return S{1.5} < S{2.5} ? 42 : 1; }
