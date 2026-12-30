/* cf-test
purpose = "Check the inherited name of a base specialization."
clauses = ["class.access.base"]
mode = "diagnose"
code = "E.member.access"
*/
template<class T> struct B {
  static constexpr int k = 42;
};
class D : B<int> {};
int main() { return D::B::k; } // cf-fail
