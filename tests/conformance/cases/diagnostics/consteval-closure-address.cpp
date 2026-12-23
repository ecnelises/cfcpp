/* cf-test
purpose = "Prevent a conversion thunk for a consteval closure from escaping."
clauses = ["expr.const","dcl.constexpr"]
mode = "diagnose"
code = "E.immediate.address"
*/
consteval int twice(int i) { return i * 2; }
int (*p)(int) = [](int n) consteval { return twice(n); }; // cf-fail
