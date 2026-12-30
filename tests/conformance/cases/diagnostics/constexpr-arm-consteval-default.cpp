/* cf-test
purpose = "Disallow entering a runtime arm through an outer default label."
clauses = ["stmt.label", "stmt.switch"]
mode = "diagnose"
code = "E.jump.enter"
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  switch (2) {
    if !consteval {
    default: // cf-fail
      return 0;
    }
  }
  return 42;
}
int main() { return f(42); }
