/* cf-test
purpose = "A constexpr constructor cannot leave a pointer-to-member subobject indeterminate in a constant initializer."
clauses = ["expr.const", "dcl.constexpr"]
mode = "diagnose"
code = "E.constexpr"
years = [23, 26]
*/
struct S { int n; };
struct Box {
  int S::*p;
  constexpr Box() {}
};
constexpr Box obj; // cf-fail
