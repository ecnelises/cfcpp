/* cf-test
purpose = "Reject a protected base qualifier from unrelated code."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int n = 42;
};
struct D : protected B {};
int main() { return D::B::n; } // cf-fail
