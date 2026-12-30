/* cf-test
purpose = "Reject invalid initialization in an unselected branch."
clauses = ["stmt.if", "dcl.init"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    int x = "oops"; // cf-fail
  }
  return v;
}
