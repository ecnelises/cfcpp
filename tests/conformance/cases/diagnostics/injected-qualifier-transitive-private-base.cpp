/* cf-test
purpose = "Check an inaccessible edge in an indirect base path."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int n = 42;
};
class D : B {};
struct E : D {};
int main() { return E::B::n; } // cf-fail
