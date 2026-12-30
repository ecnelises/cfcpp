/* cf-test
purpose = "Use a converting constructor to select a return operand."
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
C make() { return f; }
int main() { return make().n; }
