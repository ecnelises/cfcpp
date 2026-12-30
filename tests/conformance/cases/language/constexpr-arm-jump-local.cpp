/* cf-test
purpose = "Permit a goto and its label within the selected arm."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (true) {
    goto l;
  l:
    return 42;
  }
  return 0;
}
