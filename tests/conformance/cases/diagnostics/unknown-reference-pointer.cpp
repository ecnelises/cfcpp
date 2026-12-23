/* cf-test
purpose = "Do not treat a pointer loaded from a parameter like a reference."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct X {
  constexpr int n() const { return 42; }
};
void g(X *p) { static_assert(p->n() == 42); } // cf-fail
