/* cf-test
purpose = "Reject an unknown value read through a constexpr callee."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr int read(const int &x) { return x; } // cf-fail
void g(const int &x) { static_assert(read(x) == 42); } // cf-call
