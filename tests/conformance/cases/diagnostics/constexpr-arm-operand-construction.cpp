/* cf-test
purpose = "Reject an invalid construction even without a deduction obligation."
clauses = ["dcl.spec.auto", "expr.type.conv"]
mode = "diagnose"
code = "E.sema"
*/
struct X {};
auto f() {
  if constexpr (false) {
    return X(1); // cf-fail
  }
  return 42;
}
int main() { return f(); }
