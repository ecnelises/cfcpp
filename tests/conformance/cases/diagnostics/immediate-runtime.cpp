/* cf-test
purpose = "An immediate invocation outside an immediate context must produce a constant expression."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int twice(int n) { return n + n; }
int f(int n) {
    return twice(n); // cf-fail
}
