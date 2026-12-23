/* cf-test
purpose = "A pointer to a bit-field member cannot be formed."
clauses = ["class.bit","expr.unary.op"]
mode = "diagnose"
code = "E.bitfield.address"
*/
struct S {
  unsigned x : 2;
};
auto p = &S::x; // cf-fail
