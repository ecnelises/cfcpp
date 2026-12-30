/* cf-test
purpose = "Repeating the injected name does not grant access."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int v = 42;
};
class D : B {};
int main() { return D::B::B::v; } // cf-fail
