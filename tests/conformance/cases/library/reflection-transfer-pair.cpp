/* cf-test
purpose = "Copy a pair with a reflection in its first member and move-assign both elements."
clauses = ["pairs.pair", "basic.types.general", "expr.const.imm"]
years = [26]
mode = "run"
result = 42
*/
#include <utility>
using I = decltype(^^::);
using T = std::pair<I, int>;
consteval bool check() {
  T a(^^int, 42);
  T copy = a;
  T moved = static_cast<T &&>(copy);
  T b(^^bool, 1);
  b = moved;
  if (!(b.first == (^^int)&&b.second == 42))
    return false;
  T other(^^bool, 1);
  other = static_cast<T &&>(b);
  return other.first == (^^int)&&other.second == 42;
}
static_assert(check());
int main() { return 42; }
