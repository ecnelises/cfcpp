/* cf-test
purpose = "A constructor leaving a member pointer untouched preserves its static zero-initialized value."
clauses = ["basic.start.static", "dcl.init", "conv.mem"]
mode = "run"
result = 42
*/
struct S { int i; };
using P = int S::*;
struct Box {
  P p;
  int n;
  constexpr Box(int v) : n(v) {}
};
Box b(42);
int main() { return b.p ? 1 : b.n; }
