/* cf-test
purpose = "Match a case to an inner switch in a selected arm."
clauses = ["stmt.label", "stmt.switch"]
mode = "run"
result = 42
*/
int main() {
  if constexpr (true) {
    switch (2) {
    case 2:
      return 42;
    }
  }
  return 0;
}
