/* cf-test
purpose = "Check names in a consteval statement nested in a discarded constexpr arm."
clauses = ["stmt.label", "stmt.if"]
mode = "diagnose"
code = "E.lookup.name"
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if constexpr (false) {
    if consteval {
      return missing; // cf-fail
    }
  }
  return i;
}
int main() { return f(42); }
