/* cf-test
purpose = "The sizeof operator cannot be applied to a bit-field expression."
clauses = ["class.bit","expr.sizeof"]
mode = "diagnose"
code = "E.bitfield.sizeof"
*/
struct S {
  unsigned n : 6;
};
int main() {
  S s{};
  return sizeof(s.n); // cf-fail
}
