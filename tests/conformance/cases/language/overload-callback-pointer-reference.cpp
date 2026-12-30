/* cf-test
purpose = "Bind a converted pointer to a const reference parameter of the constructor."
clauses = ["dcl.init.ref", "over.over"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*const &p)(int)) : n(p(41)) {}
};
int g(C c) { return c.n; }
int main() { return g(f); }
