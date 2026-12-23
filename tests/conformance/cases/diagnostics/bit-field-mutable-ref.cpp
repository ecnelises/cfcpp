/* cf-test
purpose = "A non-const lvalue reference cannot bind directly to a bit-field."
clauses = ["class.bit"]
mode = "diagnose"
code = "E.bitfield.reference"
*/
struct S {
  unsigned n : 6;
};
int main() {
  S s{};
  unsigned &x = s.n; // cf-fail
}
