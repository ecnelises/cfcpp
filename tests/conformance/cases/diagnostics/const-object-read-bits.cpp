/* cf-test
purpose = "Reading only mutable bits of an otherwise constant object is not a constant expression."
clauses = ["expr.const","dcl.stc"]
mode = "diagnose"
code = "E.constexpr"
*/
struct X {
  int n : 6;
  mutable int m : 3;
};
constexpr X q{21, 1};
static_assert(q.m == 1); // cf-fail
