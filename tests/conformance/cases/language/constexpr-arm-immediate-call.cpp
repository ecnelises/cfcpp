/* cf-test
purpose = "Permit a valid immediate call in a discarded initializer."
clauses = ["stmt.if", "expr.const"]
mode = "run"
result = 42
*/
consteval int g(int i) { return i; }
int main() {
  if constexpr (false) {
    auto i = g(42);
  }
  return 42;
}
