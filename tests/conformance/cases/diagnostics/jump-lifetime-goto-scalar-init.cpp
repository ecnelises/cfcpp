/* cf-test
purpose = "Reject bypassing an explicit scalar initializer."
clauses = ["stmt.dcl", "stmt.goto"]
mode = "diagnose"
code = "E.jump.init"
*/
int test(int n) {
  if (n)
    goto target; // cf-fail
  int x = 1;
  return 3;
target: {
  x = 42;
  return x;
}
}
int main() { return test(1); }
