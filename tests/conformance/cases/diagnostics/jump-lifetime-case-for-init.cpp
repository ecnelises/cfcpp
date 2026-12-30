/* cf-test
purpose = "Reject dispatch into a loop across its initialized index."
clauses = ["stmt.switch", "stmt.for"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  switch (1) {
    for (int i = 0; i < 2; ++i) {
    case 1: // cf-fail
      return i;
    }
  }
  return 0;
}
