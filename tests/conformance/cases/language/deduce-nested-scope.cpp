/* cf-test
purpose = "The parameter scope of a nested function pointer does not leak into the surrounding declaration."
clauses = ["basic.scope.param","dcl.fct"]
mode = "run"
result = 42
*/
int f(int v, int (*pf)(char v, decltype(v)), decltype(v) n = 40) {
  return n + v;
}
int main() { return f(2, nullptr); }
