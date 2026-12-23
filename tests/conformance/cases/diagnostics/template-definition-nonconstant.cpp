/* cf-test
purpose = "Require a constant expression for a non-inline integral static initializer."
clauses = ["class.static.data","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
int value();
struct X {
  static const int n = value(); // cf-fail
};
