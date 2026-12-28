/* cf-test
purpose = "Keep a reflection in the value state when copying and moving an expected."
clauses = ["expected.object.cons", "expected.object.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <expected>
using I = decltype(^^::);
using T = std::expected<I, int>;
consteval bool check() {
  T a(^^int);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b;
  b = moved;
  if (!(b.has_value() && *b == ^^int))
    return false;
  T other;
  other = static_cast<T &&>(b);
  return other.has_value() && *other == ^^int;
}
static_assert(check());
int main() { return 42; }
