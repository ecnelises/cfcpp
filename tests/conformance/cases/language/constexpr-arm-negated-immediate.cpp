/* cf-test
purpose = "Preserve the immediate else of a negated consteval condition."
clauses = ["stmt.label", "expr.const"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if !consteval {
    return i;
  } else {
    if constexpr (false)
      return get(i);
    return 0;
  }
}
int main() { return f(42); }
