/* cf-test
purpose = "Resolve an address in a class return statement."
clauses = ["over.match.copy", "over.over", "expr.unary.op"]
mode = "run"
result = 42
*/
int f(int n) { return n + 1; }
void f();
struct C {
  int n;
  C(int (*p)(int)) : n(p(41)) {}
};
C make() { return &f; }
int main() { return make().n; }
