/* cf-test
purpose = "Reject the inherited class name across a private base edge."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int n = 42;
};
class D : B {};
int main() { return D::B::n; } // cf-fail
