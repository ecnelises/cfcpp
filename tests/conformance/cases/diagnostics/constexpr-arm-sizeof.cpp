/* cf-test
purpose = "Require a complete type at a discarded sizeof expression."
clauses = ["stmt.if", "expr.sizeof"]
mode = "diagnose"
code = "E.sema"
*/
class X;
int main() {
  if constexpr (false) {
    sizeof(X); // cf-fail
  }
  return 42;
}
class X {};
