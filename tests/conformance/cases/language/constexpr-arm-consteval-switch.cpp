/* cf-test
purpose = "Permit a nested switch in the runtime arm."
clauses = ["stmt.label", "stmt.switch"]
mode = "run"
result = 42
years = [23, 26]
*/
consteval int get(int n) { return n; }
int f(int i) {
  if !consteval {
    switch (2) {
    case 2:
      return 42;
    }
  }
  return 0;
}
int main() { return f(42); }
