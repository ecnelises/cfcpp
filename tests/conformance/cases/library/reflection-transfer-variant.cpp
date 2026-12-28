/* cf-test
purpose = "Select a reflected first alternative and transfer it in place."
clauses = ["variant.ctor", "variant.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <variant>
using I = decltype(^^::);
using T = std::variant<I, int>;
consteval bool check() {
  T a(^^int);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b;
  b = moved;
  if (!(b.index() == 0 && std::get<0>(b) == ^^int))
    return false;
  T other;
  other = static_cast<T &&>(b);
  return other.index() == 0 && std::get<0>(other) == ^^int;
}
static_assert(check());
int main() { return 42; }
