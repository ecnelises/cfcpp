/* cf-test
purpose = "Reject a reference bound to a base of a temporary derived object."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct B {
  int x;
};
struct D : B {};
struct A {
  const B &r;
  A() : r(D{}) {} // cf-fail
};
int main() { return 0; }
