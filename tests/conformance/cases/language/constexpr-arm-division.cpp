/* cf-test
purpose = "An unevaluated control path may contain runtime division that is never executed."
clauses = ["stmt.if", "expr.mul"]
mode = "run"
result = 42
*/
int main() {
  int v = 42;
  if constexpr (false) {
    int z = 0;
    return 5 / z;
  }
  return v;
}
