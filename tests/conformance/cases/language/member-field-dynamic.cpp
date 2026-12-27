/* cf-test
purpose = "Dynamic initialization observes the null member pointer supplied by static zero-initialization."
clauses = ["basic.start.static", "basic.start.dynamic", "dcl.init", "conv.mem"]
mode = "run"
result = 42
*/
struct S { int x; };
using P = int S::*;
struct Box {
  P p;
  int n;
  Box() : n(p ? 1 : 42) {}
};
Box b;
int main() { return b.n; }
