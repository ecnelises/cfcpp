/* cf-test
purpose = "Permit break within a loop in a discarded branch."
clauses = ["stmt.label", "stmt.break"]
mode = "run"
result = 42
*/
int main() {
  int v = 42;
  if constexpr (false) {
    for (;;)
      break;
  }
  return v;
}
