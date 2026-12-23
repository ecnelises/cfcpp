/* cf-test
purpose = "The built-in comma expression preserves the bit-field nature of its right operand."
clauses = ["class.bit","expr.unary.op"]
mode = "diagnose"
code = "E.bitfield.address"
*/
struct S {
  unsigned x : 3, y;
};
int main() {
  S s{};
  auto p = &(0, s.x); // cf-fail
}
