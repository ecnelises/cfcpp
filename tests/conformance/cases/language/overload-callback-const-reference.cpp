/* cf-test
purpose = "Materialize a callback object for a const reference parameter."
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
int g(const C &c) { return c.n; }
int main() { return g(f); }
