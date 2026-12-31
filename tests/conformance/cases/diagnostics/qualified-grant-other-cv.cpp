/* cf-test
purpose = "Withhold friendship from the non-const overload."
clauses = ["class.conv.fct", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  operator int() const;
  operator int();
};
class B {
  friend A::operator int() const;
  static constexpr int n = 42;
};
A::operator int() { return B::n; } // cf-fail
int main() { return A{}; }
