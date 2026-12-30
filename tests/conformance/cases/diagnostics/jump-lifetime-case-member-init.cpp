/* cf-test
purpose = "Reject a default construction that runs a member initializer."
clauses = ["stmt.switch", "class.ctor"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  switch (n) {
  case 0:
    struct Q {
      int x = 0;
    };
    Q q;
    break;
  case 1: // cf-fail
    q.x = 42;
    return q.x;
  }
  return 1;
}
int main() { return test(1); }
