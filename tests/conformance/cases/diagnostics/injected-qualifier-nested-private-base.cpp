/* cf-test
purpose = "Reject a nested type reached through an inaccessible class name."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  struct V {
    int n = 42;
  };
};
class D : B {};
int main() {
  D::B::V v; // cf-fail
  return v.n;
}
