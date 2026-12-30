/* cf-test
purpose = "A derived using-declaration cannot cross its base's private inheritance edge."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
struct B {
  static constexpr int x = 42;
};
class D : B {};
struct E : D {
  using D::B::x; // cf-fail
};
int main() { return E::x; }
