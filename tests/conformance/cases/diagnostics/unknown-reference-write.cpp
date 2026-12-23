/* cf-test
purpose = "Reject a write to a binding from outside the evaluation."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
constexpr int write(int &x) { return x = 42; } // cf-fail
void f(int &x) { static_assert(write(x) == 42); } // cf-call
