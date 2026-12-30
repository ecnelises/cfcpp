/* cf-test
purpose = "Use a parameter in an unevaluated sizeof operand."
clauses = ["dcl.fct.default", "expr.sizeof"]
mode = "run"
result = 42
*/
struct S {
  int f(int E = 1, int n = sizeof(E)) { return n + 38; }
};
int main() { return S{}.f(); }
