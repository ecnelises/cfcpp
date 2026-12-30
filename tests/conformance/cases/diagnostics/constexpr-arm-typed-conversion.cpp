/* cf-test
purpose = "Check the operand conversion for an explicitly typed function."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    return "x"; // cf-fail
  }
  return v;
}
