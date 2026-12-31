/* cf-test
purpose = "Keep a braced parameter inside parenthesized functional conversions and local direct initialization."
clauses = ["module.import", "dcl.init.list", "expr.type.conv", "dcl.init"]
units = ["units/semantic_argument_constructor.cppm"]
mode = "run"
result = 42
*/
import semantic_argument_constructor;
struct Sum {
  int n;
  constexpr Sum(int x, int y = 0) : n(x + y) {}
};
static_assert(construct<Sum>(42).n == 42);
static_assert(local<Sum>(40) == 42);
int main() { return pair_value<Sum>(13).n + 27; }
