/* cf-test
purpose = "Bind the selected function lvalue to a function rvalue reference parameter."
clauses = ["dcl.init.ref", "over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (&&p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
