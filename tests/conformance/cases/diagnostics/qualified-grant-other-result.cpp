/* cf-test
purpose = "Withhold friendship from a conversion to another type."
clauses = ["class.conv.fct", "class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
struct A {
  operator int();
  operator double();
};
class B {
  friend A::operator int();
  static constexpr int n = 42;
};
A::operator double() { return B::n; } // cf-fail
int main() { return (double)A{}; }
