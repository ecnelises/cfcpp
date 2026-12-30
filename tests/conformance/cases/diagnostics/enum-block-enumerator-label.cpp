/* cf-test
purpose = "An enumerator cannot serve as a target for goto."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  goto code; // cf-fail
  enum : unsigned { code = 42 };
  return code;
}
