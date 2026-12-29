/* cf-test
purpose = "Preserve the type of a spaceship with no exception specification across out-of-class defaulting."
clauses = ["except.spec", "class.compare.default", "class.spaceship"]
mode = "run"
result = 42
*/
#include <compare>
struct X {
  int a;
  std::strong_ordering operator<=>(const X &) const;
};
X x{}, y{};
bool before() { return !noexcept(x <=> y); }
std::strong_ordering X::operator<=>(const X &) const = default;
int main() { return before() && !noexcept(x <=> y) ? 42 : 1; }
