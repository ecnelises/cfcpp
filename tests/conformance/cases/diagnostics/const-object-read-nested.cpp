/* cf-test
purpose = "A nested mutable subobject remains ineligible for a constant read."
clauses = ["expr.const","dcl.stc"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n;
  mutable int m;
};
struct W {
  X a[2];
};
constexpr W w{};
static_assert(w.a[1].m == 0); // cf-fail
