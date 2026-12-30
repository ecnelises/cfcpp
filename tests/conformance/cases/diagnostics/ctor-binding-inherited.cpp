/* cf-test
purpose = "Reject a derived reference member bound to a temporary by an inherited constructor."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct B {
  B(int) {}
};
struct A : B {
  using B::B;
  const int &r = 42;
};
int main() {
  A a(3); // cf-fail
  return 0;
}
