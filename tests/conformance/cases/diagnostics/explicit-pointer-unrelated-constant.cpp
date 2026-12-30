/* cf-test
purpose = "Reject unrelated object pointer reinterpretation during constant evaluation."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int x = 42;
constexpr auto p = (double *)&x; // cf-fail
int main() { return 42; }
