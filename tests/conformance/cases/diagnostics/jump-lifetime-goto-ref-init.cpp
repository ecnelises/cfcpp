/* cf-test
purpose = "Reject bypassing a reference initializer."
clauses = ["stmt.dcl", "dcl.init.ref"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  if (n)
    goto target; // cf-fail
  int &r = n;
  return 3;
target: {
  r = 42;
  return r;
}
}
int main() { return test(1); }
