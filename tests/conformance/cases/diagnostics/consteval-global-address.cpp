/* cf-test
purpose = "Reject an immediate function address stored in a global pointer."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
auto p = &twice; // cf-fail
