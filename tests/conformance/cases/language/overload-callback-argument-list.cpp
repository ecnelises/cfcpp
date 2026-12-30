/* cf-test
purpose = "Select a callback in a braced argument."
clauses = ["class.conv.ctor", "over.ics.list"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g({f}); }
