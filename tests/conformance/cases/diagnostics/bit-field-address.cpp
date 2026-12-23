/* cf-test
purpose = "Taking the address of a bit-field is ill-formed."
clauses = ["class.bit","expr.unary.op"]
mode = "diagnose"
code = "E.bitfield.address"
*/
struct S {
  unsigned x : 2;
};
int main() {
  S s{};
  auto p = &s.x; // cf-fail
}
