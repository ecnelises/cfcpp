/* cf-test
purpose = "A discarded return in an int function still requires a value."
clauses = ["dcl.spec.auto", "stmt.return"]
mode = "diagnose"
code = "E.return"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    return; // cf-fail
  }
  return v;
}
