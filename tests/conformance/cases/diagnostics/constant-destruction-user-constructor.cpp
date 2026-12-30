/* cf-test
purpose = "Reject division by zero in the destructor following a user-provided constructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr X(int i) : n(i) {}
  constexpr ~X() { n = 84 / n; } // cf-fail
};
constexpr X x(0);
int main() { return 42; }
