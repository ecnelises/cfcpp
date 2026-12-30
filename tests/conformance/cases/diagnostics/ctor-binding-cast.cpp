/* cf-test
purpose = "Reject a cast that exposes a temporary through a const reference."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  const int &r;
  A() : r(static_cast<const int &>(42)) {} // cf-fail
};
int main() { return 0; }
