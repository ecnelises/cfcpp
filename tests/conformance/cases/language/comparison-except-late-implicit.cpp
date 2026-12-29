/* cf-test
purpose = "Do not introduce an equality operator for an out-of-class defaulted spaceship."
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
std::strong_ordering X::operator<=>(const X &) const = default;
template<class T>
concept E = requires(T x) { x == x; };
int main() { return !E<X> ? 42 : 1; }
