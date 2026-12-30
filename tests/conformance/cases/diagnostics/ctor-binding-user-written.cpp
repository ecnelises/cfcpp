/* cf-test
purpose = "Reject the default member initializer used in a user-written constructor."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  A() {} // cf-fail
  const int &r = 42;
};
int main() { return 0; }
