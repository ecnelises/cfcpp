/* cf-test
purpose = "Reject integer-to-pointer reinterpretation in a constant initializer."
clauses = ["expr.reinterpret.cast", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
constexpr auto a = (int *)1; // cf-fail
int main() { return 42; }
