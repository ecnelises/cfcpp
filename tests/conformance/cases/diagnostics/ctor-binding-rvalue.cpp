/* cf-test
purpose = "Reject a temporary bound to an rvalue reference member."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  int &&r;
  A() : r(42) {} // cf-fail
};
int main() { return 0; }
