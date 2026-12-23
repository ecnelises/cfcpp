/* cf-test
purpose = "Permit at most one definition providing storage for a class constant."
clauses = ["class.static.data","basic.def.odr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct X {
  static const int n = 42;
};
const int X::n;
const int X::n; // cf-fail
