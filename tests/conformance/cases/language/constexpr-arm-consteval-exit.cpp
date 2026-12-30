/* cf-test
purpose = "Permit a jump out of the runtime arm of if not consteval."
clauses = ["stmt.label", "stmt.if"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if !consteval {
    goto l;
  }
  return 0;
l:
  return 42;
}
int main() { return f(42); }
