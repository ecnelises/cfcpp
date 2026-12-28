/* cf-test
purpose = "Replace an integer alternative with a reflection on assignment."
clauses = ["variant.ctor", "variant.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <variant>
using I = decltype(^^::);
using T = std::variant<int, I>;
consteval bool check() {
  T a(^^int);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b;
  b = moved;
  if (!(b.index() == 1 && std::get<1>(b) == ^^int))
    return false;
  T other;
  other = static_cast<T &&>(b);
  return other.index() == 1 && std::get<1>(other) == ^^int;
}
static_assert(check());
int main() { return 42; }
