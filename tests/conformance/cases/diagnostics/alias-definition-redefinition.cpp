/* cf-test
purpose = "Reject a second definition of the same named class."
clauses = ["dcl.typedef", "basic.def.odr"]
mode = "diagnose"
code = "E.sema"
*/
struct B {
  int x;
};
using A = struct B { // cf-fail
  int y;
};
int main() { return 42; }
