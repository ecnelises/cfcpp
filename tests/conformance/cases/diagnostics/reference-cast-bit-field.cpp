/* cf-test
purpose = "Reject a mutable reference to a bit-field."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.bitfield.reference"
*/
struct X {
  unsigned x : 7;
};
int main() {
  X x{42};
  int &r = (int &)x.x; // cf-fail
  return r;
}
