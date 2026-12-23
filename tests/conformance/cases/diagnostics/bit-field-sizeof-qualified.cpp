/* cf-test
purpose = "A qualified bit-field name cannot be an operand of sizeof."
clauses = ["class.bit","expr.sizeof"]
mode = "diagnose"
code = "E.bitfield.sizeof"
*/
struct S {
  unsigned n : 4;
};
int main() {
  return sizeof(S::n); // cf-fail
}
