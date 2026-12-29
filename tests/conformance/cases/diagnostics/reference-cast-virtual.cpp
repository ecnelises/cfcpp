/* cf-test
purpose = "Reject a downcast through a virtual base even in cast notation."
clauses = ["expr.cast"]
mode = "diagnose"
code = "E.cast.virtual-base"
*/
struct A {
  int x;
};
struct B : virtual A {};
int main() {
  B b;
  A &a = b;
  B &y = (B &)a; // cf-fail
  return &y == &b ? 42 : 1;
}
