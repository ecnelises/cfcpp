/* cf-test
purpose = "Require the declaring class before adjusting virtual pointers through two nonzero base offsets."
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
consteval bool rejects(std::meta::info member) {
  try {
    (void)std::meta::extract<Method>(member);
    return false;
  } catch (const std::meta::exception &) { return true; }
}
static_assert(rejects(^^Pair::read) && rejects(^^Right::read));
constexpr Method p =
    std::meta::extract<int (Pair::*)(int) const>(^^Pair::read);
constexpr Method q =
    std::meta::extract<int (Right::*)(int) const>(^^Right::read);
constexpr int check(const Value &v) {
  if ((v.*p)(1) != 22) return 1;
  return (v.*q)(11);
}
static_assert(check(Value{}) == 42);
int main() { return check(Value{}); }
