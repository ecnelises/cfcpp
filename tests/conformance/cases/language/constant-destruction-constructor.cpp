/* cf-test
purpose = "Start destruction with the value returned from a constructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "run"
result = 42
*/
struct X {
  int n;
  constexpr X(int i) : n(i) {}
  constexpr ~X() { n = 84 / n; }
};
constexpr X x(2);
int main() { return x.n + 40; }
