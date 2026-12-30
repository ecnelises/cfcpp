/* cf-test
purpose = "Reject dispatch across reference binding."
clauses = ["stmt.switch", "dcl.init.ref"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  switch (n) {
  case 0:
    int &r = n;
    break;
  case 1: { // cf-fail
    r = 42;
    return r;
  }
  }
  return 0;
}
int main() { return test(1); }
