/* cf-test
purpose = "Check the type of a non-inline static member with in-class initializer."
clauses = ["class.static.data"]
mode = "diagnose"
code = "E.decl.redefinition"
*/
struct X {
  static const int n = 42;
};
const char X::n; // cf-fail
