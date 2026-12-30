/* cf-test
purpose = "Check signed overflow inside the destructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr ~X() { ++n; } // cf-fail
};
constexpr X x{2147483647};
int main() { return 42; }
