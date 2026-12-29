/* cf-test
purpose = "Reject binding a base assignment result to a derived reference."
clauses = ["class.copy.assign", "dcl.init.ref"]
mode = "diagnose"
code = "E.type.reference"
*/
struct B {
  int n;
};
struct D : B {
  using B::operator=;
  int x;
};
int main() {
  D d{{0}, 22}, e{{20}, 99};
  D &r = d.B::operator=(e); // cf-fail
  return d.n + d.x;
}
