/* cf-test
purpose = "Permit an inner goto to a label in its enclosing discarded arm."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (false) {
    if constexpr (true) {
      goto l;
    }
  l:
    return 1;
  }
  return 42;
}
