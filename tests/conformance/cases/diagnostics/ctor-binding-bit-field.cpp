/* cf-test
purpose = "Reject the materialized copy of a bit-field used by a reference mem-initializer."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct D {
  int n : 7;
};
struct A {
  const int &r;
  A(D &d) : r(d.n) {} // cf-fail
};
int main() { return 0; }
