/* cf-test
purpose = "Check access on the original constructor at the use site."
clauses = ["class.inhctor.init", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class Base {
  Base(int) {}
};
struct Derived : Base {
  using Base::Base;
};
int main() {
  Derived d(1); // cf-fail
}
