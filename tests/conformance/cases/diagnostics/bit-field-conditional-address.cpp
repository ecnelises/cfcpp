/* cf-test
purpose = "A conditional glvalue with a bit-field arm is a bit-field."
clauses = ["class.bit","expr.unary.op"]
mode = "diagnose"
code = "E.bitfield.address"
*/
struct S {
  unsigned x : 3, y;
};
int main() {
  S s{};
  auto p = &(true ? s.x : s.y); // cf-fail
}
