/* cf-test
purpose = "Keep a grant to one constructor from extending to another overload."
clauses = ["class.friend", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
int r;
struct A {
  A(int);
  A(double);
};
class B {
  friend A::A(int);
  static constexpr int n = 42;
};
A::A(double) { r = B::n; } // cf-fail
int main() {
  A a(0.0);
  return r;
}
