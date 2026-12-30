/* cf-test
purpose = "Reject dispatch across aggregate list initialization."
clauses = ["stmt.switch", "dcl.init.list"]
mode = "diagnose"
code = "E.jump.init"
*/
struct S {
  int x;
};
void set(int &v) { v = 42; }
int test(int n) {
  switch (n) {
  case 0:
    S a{};
    break;
  case 1: { // cf-fail
    set(a.x);
    return a.x;
  }
  }
  return 0;
}
int main() { return test(1); }
