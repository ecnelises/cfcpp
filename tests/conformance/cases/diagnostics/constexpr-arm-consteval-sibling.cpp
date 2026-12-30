/* cf-test
purpose = "Reject a jump between consteval arms."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump.enter"
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if consteval {
    goto l; // cf-fail
  } else {
  l:
    return 42;
  }
}
int main() { return f(42); }
