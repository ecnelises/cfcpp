/* cf-test
purpose = "Change an expected from the value state to a reflected error on assignment."
clauses = ["expected.object.cons", "expected.object.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <expected>
using I = decltype(^^::);
using T = std::expected<int, I>;
consteval bool check() {
  T a(std::unexpect, ^^int);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b;
  b = moved;
  if (!(!b.has_value() && b.error() == ^^int))
    return false;
  T other;
  other = static_cast<T &&>(b);
  return !other.has_value() && other.error() == ^^int;
}
static_assert(check());
int main() { return 42; }
