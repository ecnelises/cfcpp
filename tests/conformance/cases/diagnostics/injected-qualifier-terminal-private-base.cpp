/* cf-test
purpose = "Reject use of an inaccessible injected name as an ordinary type."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  int n = 42;
};
class D : B {};
int main() {
  D::B b; // cf-fail
  return b.n;
}
