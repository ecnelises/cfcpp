/* cf-test
purpose = "Check a failing static assertion in an ordinary function."
clauses = ["stmt.if", "dcl.pre"]
mode = "diagnose"
code = "E.static_assert"
*/
int main() {
  int v = 42;
  if constexpr (false) {
    static_assert(false); // cf-fail
  }
  return v;
}
