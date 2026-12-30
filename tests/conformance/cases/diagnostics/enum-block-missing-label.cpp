/* cf-test
purpose = "Diagnose a missing label at the goto statement."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  goto missing; // cf-fail
  return 42;
}
