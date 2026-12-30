/* cf-test
purpose = "Check the written qualifier of a data member pointer."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  int n = 42;
};
class D : B {};
int main() {
  int B::*p = &D::B::n; // cf-fail
  return B{}.*p;
}
