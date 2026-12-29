/* cf-test
purpose = "Keep the exception specification of a declared spaceship when defaulted outside the class."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct X {
  int a;
  std::strong_ordering operator<=>(const X &) const noexcept(false);
};
X x{}, y{};
static_assert(!noexcept(x <=> y));
std::strong_ordering X::operator<=>(const X &) const noexcept(false) = default;
int main() { return !noexcept(x <=> y) ? 42 : 1; }
