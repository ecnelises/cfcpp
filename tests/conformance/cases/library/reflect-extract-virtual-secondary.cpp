/* cf-test
purpose = "Extract a virtual override as a derived member pointer when the declaring class and the original virtual method both have nonzero offsets."
clauses = ["meta.reflection.extract", "conv.mem", "class.virtual", "expr.mptr.oper"]
years = [26]
mode = "run"
result = 42
*/
#include <meta>

struct Pad { virtual constexpr int first() const { return 9; } };
struct Left { virtual constexpr int id() const { return 1; } };
struct Right { virtual constexpr int read(int) const = 0; };
struct Pair : Left, Right {
  int n = 20;
  constexpr int read(int x) const override { return n + x; }
};
struct Value : Pad, Pair {
  constexpr int read(int x) const override { return n + 2 * x; }
};
using Method = int (Value::*)(int) const;
constexpr auto p = std::meta::extract<Method>(^^Pair::read);
constexpr auto q = std::meta::extract<Method>(^^Right::read);
constexpr int check(const Value &v) {
  if ((v.*p)(1) != 22) return 1;
  return (v.*q)(11);
}
static_assert(check(Value{}) == 42);
int main() { return check(Value{}); }
