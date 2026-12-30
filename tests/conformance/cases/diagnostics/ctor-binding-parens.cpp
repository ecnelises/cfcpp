/* cf-test
purpose = "Reject a scalar temporary in the constructor's mem-initializer."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  const int &r;
  A() : r(42) {} // cf-fail
};
int main() { return 0; }
