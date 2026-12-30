/* cf-test
purpose = "Reject a discarded continue outside a loop."
clauses = ["stmt.label", "stmt.cont"]
mode = "diagnose"
code = "E.sema"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    continue; // cf-fail
  }
  return v;
}
