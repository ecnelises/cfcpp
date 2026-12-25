/* cf-test
purpose = "Reject non-zero pointer arithmetic on an unknown-bound array reference during constant evaluation."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
void f(int (&a)[]) { static_assert(&a[1] != &a[0]); } // cf-fail
