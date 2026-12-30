/* cf-test
purpose = "Allow a converting constructor with a defaulted trailing parameter."
clauses = ["over.match.copy", "dcl.fct.default"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int), int delta = 1) : n(p(40) + delta) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
