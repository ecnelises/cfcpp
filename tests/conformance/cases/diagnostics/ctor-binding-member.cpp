/* cf-test
purpose = "Reject a reference member that binds to a field of a class prvalue."
clauses = ["class.base.init", "class.temporary"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct D {
  int x;
};
struct A {
  const int &r;
  A() : r(D{42}.x) {} // cf-fail
};
int main() { return 0; }
