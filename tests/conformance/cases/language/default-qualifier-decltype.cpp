/* cf-test
purpose = "Use a parameter in an unevaluated decltype operand."
clauses = ["dcl.fct.default", "dcl.type.decltype"]
mode = "run"
result = 42
*/
struct S {
  int f(int E = 1, int n = decltype(E)(42)) { return n; }
};
int main() { return S{}.f(); }
