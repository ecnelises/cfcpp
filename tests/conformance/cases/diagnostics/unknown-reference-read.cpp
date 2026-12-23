/* cf-test
purpose = "Reject conversion to the runtime value of a reference parameter."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
void f(const int &x) { static_assert(x == 42); } // cf-fail
