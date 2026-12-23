/* cf-test
purpose = "Reject immediate calls on a parameter of a non-template constexpr function."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
*/
consteval int twice(int i) { return i * 2; }
constexpr int f(int n) { return twice(n); } // cf-fail
