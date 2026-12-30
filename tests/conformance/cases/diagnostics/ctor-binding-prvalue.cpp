/* cf-test
purpose = "Reject binding a reference member to the scalar result of a function call."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
int make();
struct A {
  const int &r;
  A() : r(make()) {} // cf-fail
};
int main() { return 0; }
