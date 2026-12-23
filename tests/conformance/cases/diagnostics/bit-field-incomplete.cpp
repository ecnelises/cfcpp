/* cf-test
purpose = "A constexpr object requires all named bit-fields to have been initialized."
clauses = ["class.bit","expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
struct S {
  unsigned x : 3;
  unsigned y : 5;
  constexpr S() : x(2) {}
};
constexpr S s; // cf-fail
