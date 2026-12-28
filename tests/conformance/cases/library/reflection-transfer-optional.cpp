/* cf-test
purpose = "Copy and move a reflection into a disengaged optional."
clauses = ["optional.ctor", "optional.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <optional>
using I = decltype(^^::);
using T = std::optional<I>;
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
