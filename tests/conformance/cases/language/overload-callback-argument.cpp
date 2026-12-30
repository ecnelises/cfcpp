/* cf-test
purpose = "Construct a by-value parameter from an unresolved overloaded function."
clauses = ["over.match.copy", "over.over"]
mode = "run"
result = 42
*/
struct C {
  C(int (*p)(int)) : n(p(41)) {}
  int n;
};
int f(int n) { return n + 1; }
void f();
int g(C c) { return c.n; }
int main() { return g(f); }
