/* cf-test
purpose = "Reject dispatch across a scalar initializer."
clauses = ["stmt.switch", "stmt.dcl"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  switch (n) {
  case 0:
    int x = 1;
    break;
  case 1: { // cf-fail
    x = 42;
    return x;
  }
  }
  return 0;
}
int main() { return test(1); }
