/* cf-test
purpose = "Empty lists and functional conversions produce null member pointers distinct from a pointer to the first member."
clauses = ["dcl.init", "conv.mem", "conv.bool", "expr.eq"]
mode = "run"
result = 42
*/
struct S { int x; };
using P = int S::*;
P get() { return {}; }
int main() {
  P p = &S::x;
  if (!p || p == P() || P{} != nullptr || get() || static_cast<P>(0))
    return 1;
  p = {};
  return p == nullptr ? 42 : 2;
}
