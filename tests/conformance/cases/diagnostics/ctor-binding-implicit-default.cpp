/* cf-test
purpose = "Reject a temporary in an implicit default constructor."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  const int &r = 42;
};
int main() {
  A a; // cf-fail
  return 0;
}
