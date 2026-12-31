/* cf-test
purpose = "Require an existing conversion to the named type."
clauses = ["class.conv.fct"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  operator int();
};
class B {
  friend A::operator char(); // cf-fail
};
int main() { return 42; }
