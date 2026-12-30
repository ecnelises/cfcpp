/* cf-test
purpose = "Diagnose duplicate labels in sibling consteval arms."
clauses = ["stmt.label", "stmt.if"]
mode = "diagnose"
code = "E.jump"
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if consteval {
  l:
    return 0;
  } else {
  l: // cf-fail
    return 42;
  }
}
int main() { return f(42); }
