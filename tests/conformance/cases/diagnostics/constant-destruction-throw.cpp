/* cf-test
purpose = "Reject an exception escaping constant destruction."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr ~X() {
    if (n == 42)
      throw n; // cf-fail
  }
};
constexpr X x{42};
int main() { return 42; }
