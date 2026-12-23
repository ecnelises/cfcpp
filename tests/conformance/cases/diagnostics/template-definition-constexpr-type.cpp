/* cf-test
purpose = "Require matching types on a deprecated constexpr redeclaration."
clauses = ["class.static.data","depr.static.constexpr"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct X {
  static constexpr int n = 42;
};
constexpr char X::n; // cf-fail
