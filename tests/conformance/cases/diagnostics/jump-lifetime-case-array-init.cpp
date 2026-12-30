/* cf-test
purpose = "Reject dispatch across array initialization."
clauses = ["stmt.switch", "dcl.init.list"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  switch (n) {
  case 0:
    int a[2]{};
    break;
  case 1: { // cf-fail
    a[0] = 42;
    return a[0];
  }
  }
  return 0;
}
int main() { return test(1); }
