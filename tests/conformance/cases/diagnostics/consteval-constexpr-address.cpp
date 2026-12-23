/* cf-test
purpose = "Exclude an immediate function address from a constant pointer result."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
constexpr auto p = &twice; // cf-fail
