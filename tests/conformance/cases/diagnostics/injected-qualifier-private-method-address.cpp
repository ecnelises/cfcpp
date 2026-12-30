/* cf-test
purpose = "Check the written qualifier of a member function pointer."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  int get() { return 42; }
};
class D : B {};
int main() {
  int (B::*p)() = &D::B::get; // cf-fail
  return (B{}.*p)();
}
