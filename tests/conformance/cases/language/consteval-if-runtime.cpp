/* cf-test
purpose = "Permit a runtime function to contain a compile-time-only branch."
clauses = ["expr.const","stmt.if"]
mode = "run"
result = 42
hosted = false
years = [23,26]
*/
consteval int twice(int i) { return i * 2; }
int adjust(int n) {
  if consteval {
    return twice(n);
  }
  return n + 2;
}
int main() { return adjust(40); }
