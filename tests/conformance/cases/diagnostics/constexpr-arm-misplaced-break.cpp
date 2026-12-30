/* cf-test
purpose = "Reject a discarded break outside a loop or switch."
clauses = ["stmt.label", "stmt.break"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    break; // cf-fail
  }
  return v;
}
