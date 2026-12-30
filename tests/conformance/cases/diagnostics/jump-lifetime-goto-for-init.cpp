/* cf-test
purpose = "Reject bypassing the second declarator of a loop initializer."
clauses = ["stmt.dcl", "stmt.for"]
mode = "diagnose"
code = "E.jump.init"
*/
int main() {
  goto lab; // cf-fail
  for (int x, i = 0;;) {
  lab:
    x = 42;
    return x;
  }
}
