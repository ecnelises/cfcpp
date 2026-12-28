/* cf-test
purpose = "Assign a tuple with a reflection stored in the tail."
clauses = ["tuple.cnstr", "tuple.assign", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <tuple>
using I = decltype(^^::);
using T = std::tuple<int, I>;
consteval bool check() {
  T a(42, ^^int);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b(1, ^^bool);
  b = moved;
  if (!(std::get<0>(b) == 42 && std::get<1>(b) == ^^int))
    return false;
  T other(1, ^^bool);
  other = static_cast<T &&>(b);
  return std::get<0>(other) == 42 && std::get<1>(other) == ^^int;
}
static_assert(check());
int main() { return 42; }
