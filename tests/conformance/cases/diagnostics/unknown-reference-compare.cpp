/* cf-test
purpose = "Do not infer inequality from distinct reference declarations."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr bool same(int &a, int &b) { return &a == &b; } // cf-fail
void g(int &a, int &b) { static_assert(!same(a, b)); } // cf-call
