/* cf-test
purpose = "Diagnose division by zero during an immediate invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int twice(int i) { return i * 2; }
consteval int f(int n) { return 42 / n; }
int main() { return f(0); } // cf-fail
