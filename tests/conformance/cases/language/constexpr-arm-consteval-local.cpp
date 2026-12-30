/* cf-test
purpose = "Permit a jump within the runtime arm."
clauses = ["stmt.label", "stmt.if"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if !consteval {
    goto l;
  l:
    return 42;
  }
  return 0;
}
int main() { return f(42); }
