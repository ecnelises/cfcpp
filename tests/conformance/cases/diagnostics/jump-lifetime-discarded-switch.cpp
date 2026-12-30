/* cf-test
purpose = "Check case dispatch within a discarded branch."
clauses = ["stmt.dcl", "stmt.if"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  if constexpr (false) {
    switch (1) {
      int x = 42;
    case 1: // cf-fail
      return x;
    }
  }
  return 42;
}
