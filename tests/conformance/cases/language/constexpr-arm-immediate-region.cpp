/* cf-test
purpose = "Retain the immediate context when checking a discarded nested statement."
clauses = ["stmt.label", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if consteval {
    if constexpr (false) {
      return get(i);
    }
  }
  return i;
}
int main() { return f(42); }
