/* cf-test
purpose = "Resolve a goto entirely within an unselected arm."
clauses = ["stmt.label", "stmt.goto"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (false) {
    goto l;
  l:
    return 0;
  }
  return 42;
}
