/* cf-test
purpose = "Resolve a discarded jump to a label outside both arms."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (false) {
    goto l;
  }
l:
  return 42;
}
