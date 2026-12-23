/* cf-test
purpose = "Reject a read of an unknown object's scalar field."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  int i;
};
void f(X &x) { static_assert(x.i == 42); } // cf-fail
