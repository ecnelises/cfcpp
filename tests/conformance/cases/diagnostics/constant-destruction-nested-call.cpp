/* cf-test
purpose = "Trace invalid arithmetic in a nested constexpr call from the destructor."
clauses = ["dcl.constexpr", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
void outside() {}
constexpr int f(int x) { return 42 / x; } // cf-fail
struct T {
  int n;
  constexpr ~T() { n = f(n); }
};
constexpr T a{0};
int main() { return 42; }
