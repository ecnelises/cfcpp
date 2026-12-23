/* cf-test
purpose = "Prohibit a second initializer in the non-template definition."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct X {
  static const int n = 42;
};
const int X::n = 21; // cf-fail
