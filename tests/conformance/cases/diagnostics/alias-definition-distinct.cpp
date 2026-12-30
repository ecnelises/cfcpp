/* cf-test
purpose = "Reject conversion between distinct unnamed records of identical shape."
clauses = ["dcl.typedef"]
mode = "diagnose"
code = "E.type.conversion"
*/
using A = struct {
  int x;
};
using B = struct {
  int x;
};
int main() {
  A a{42};
  B b = a; // cf-fail
  return b.x;
}
