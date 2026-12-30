/* cf-test
purpose = "Reject a private class template as a nested qualifier."
clauses = ["class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  template<class> struct T {
    static constexpr int k = 42;
  };
};
int main() { return A::T<int>::k; } // cf-fail
