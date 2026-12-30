/* cf-test
purpose = "Diagnose division by zero before the program can run."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  constexpr ~X() { n = 42 / n; } // cf-fail
};
constexpr X x{0};
int main() { return 42; }
