/* cf-test
purpose = "Permit a goto leaving a selected constexpr arm."
clauses = ["stmt.label", "stmt.goto", "stmt.if"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (true) {
    goto l;
  }
l:
  return 42;
}
