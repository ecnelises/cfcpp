/* cf-test
purpose = "A real function type keeps its parameter available through its noexcept specifier."
clauses = ["basic.scope.param", "dcl.fct", "expr.sizeof"]
mode = "run"
result = 42
*/
int read(int n) noexcept { return n; }
int main() {
  int n = 42;
  auto f = (int (*)(int n) noexcept(sizeof(n) > 0)) &read;
  return f(n);
}
