/* cf-test
purpose = "Reject a private alias template as a nested qualifier."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
struct X {
  static constexpr int k = 42;
};
class A {
  template<class> using T = X;
};
int main() { return A::T<int>::k; } // cf-fail
