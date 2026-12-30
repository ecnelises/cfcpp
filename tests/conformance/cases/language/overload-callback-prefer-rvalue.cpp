/* cf-test
purpose = "Prefer the rvalue binding after the same constructor conversion."
clauses = ["over.ics.rank", "over.ics.ref"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
int g(C &&c) { return c.n; }
int g(const C &) { return 1; }
int main() { return g(f); }
