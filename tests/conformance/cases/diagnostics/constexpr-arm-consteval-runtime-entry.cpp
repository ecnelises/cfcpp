/* cf-test
purpose = "Reject entry to the runtime arm of a negated consteval condition."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  goto l; // cf-fail
  if !consteval {
  l:
    return 42;
  }
  return 0;
}
int main() { return f(42); }
