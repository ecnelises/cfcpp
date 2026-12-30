/* cf-test
purpose = "An outer switch cannot own a case label in a selected arm."
clauses = ["stmt.label", "stmt.switch"]
mode = "diagnose"
code = "E.jump.enter"
*/
int main() {
  switch (2) {
    if constexpr (true) {
    case 2: // cf-fail
      return 42;
    }
  }
  return 42;
}
