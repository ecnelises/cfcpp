/* cf-test
purpose = "Bind a converted overloaded address to a class rvalue reference."
clauses = ["dcl.init.ref", "over.ics.ref"]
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
int main() { return g(&f); }
