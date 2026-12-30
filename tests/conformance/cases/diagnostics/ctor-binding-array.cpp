/* cf-test
purpose = "Reject a materialized array bound inside the constructor."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct A {
  const int (&r)[2];
  A() : r{1, 42} {} // cf-fail
};
int main() { return 0; }
