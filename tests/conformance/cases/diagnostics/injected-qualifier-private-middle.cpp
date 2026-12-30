/* cf-test
purpose = "Check each written qualifier along an inheritance path."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int n = 42;
};
struct D : B {};
class E : D {};
int main() { return E::D::B::n; } // cf-fail
