/* cf-test
purpose = "Check the target in an unused ordinary function."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump"
*/
int f() {
  goto absent; // cf-fail
  return 42;
}
int main() { return 42; }
