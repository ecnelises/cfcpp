/* cf-test
purpose = "Reject bypassing a value-initialized array."
clauses = ["stmt.dcl", "dcl.init.list"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  if (n)
    goto target; // cf-fail
  int a[2]{};
  return 3;
target: {
  a[0] = 42;
  return a[0];
}
}
int main() { return test(1); }
