/* cf-test
purpose = "Reject dispatch when the dynamic type of a reference is unknown."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  virtual constexpr int n() const { return 42; }
};
void g(X &x) { static_assert(x.n() == 42); } // cf-fail
