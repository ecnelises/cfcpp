/* cf-test
purpose = "A discarded goto still needs a label definition."
clauses = ["stmt.label", "stmt.goto"]
mode = "diagnose"
code = "E.jump"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    goto undefined; // cf-fail
  }
  return v;
}
