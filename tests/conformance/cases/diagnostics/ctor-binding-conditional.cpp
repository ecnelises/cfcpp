/* cf-test
purpose = "Reject a conditional glvalue when one arm designates a subobject of a temporary."
clauses = ["class.base.init"]
mode = "diagnose"
code = "E.ctor.temporary"
*/
struct D {
  int x;
};
struct A {
  const int &r;
  A(bool p, D &&real) : r(p ? static_cast<D &&>(real).x : D{1}.x) {} // cf-fail
};
int main() { return 0; }
