/* cf-test
purpose = "Reject a mutable global read by an immediate invocation."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int twice(int i) { return i * 2; }
int n = 21;
int i = twice(n); // cf-fail
