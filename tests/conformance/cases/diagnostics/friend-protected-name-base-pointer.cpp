/* cf-test
purpose = "Reject a protected member pointer formed through the base."
clauses = ["class.access.base", "class.protected"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
protected:
  int n = 42;
};
struct B : A {
  friend struct F;
};
struct F {
  static int f() {
    auto p = &A::n; // cf-fail
    return B{}.*p;
  }
};
int main() { return F::f(); }
