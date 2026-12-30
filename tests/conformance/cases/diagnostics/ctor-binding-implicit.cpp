/* cf-test
purpose = "Reject a temporary introduced while converting an lvalue of another type."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  const double &r;
  A(int &n) : r(n) {} // cf-fail
};
int main() { return 0; }
