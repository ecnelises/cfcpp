/* cf-test
purpose = "Permit a consteval arm inside a discarded constexpr arm."
clauses = ["stmt.label", "stmt.if"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if constexpr (false) {
    if consteval {
      return get(i);
    } else {
      return 0;
    }
  }
  return i;
}
int main() { return f(42); }
