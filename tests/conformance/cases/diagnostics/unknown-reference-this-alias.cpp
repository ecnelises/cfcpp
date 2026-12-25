/* cf-test
purpose = "Do not assume a member of this is distinct from another unknown reference."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
years = [23,26]
*/
struct S {
  int x;
  void f(int &r) { static_assert(&this->x != &r); } // cf-fail
};
