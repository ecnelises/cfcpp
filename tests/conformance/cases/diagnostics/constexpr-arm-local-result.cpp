/* cf-test
purpose = "Check a local method result independently of the enclosing discarded region."
clauses = ["dcl.spec.auto", "class.local"]
mode = "diagnose"
code = "E.type.conversion"
*/
int main() {
  if constexpr (false) {
    struct L {
      int f() { return "x"; } // cf-fail
    };
  }
  return 42;
}
