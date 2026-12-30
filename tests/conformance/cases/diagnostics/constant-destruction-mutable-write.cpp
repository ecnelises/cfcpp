/* cf-test
purpose = "Reject a write to a mutable member whose lifetime began outside the check."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  mutable int n;
  constexpr ~X() { n = 0; } // cf-fail
};
constexpr X x{42};
int main() { return 42; }
