/* cf-test
purpose = "Require a matching object qualifier."
clauses = ["class.conv.fct"]
mode = "diagnose"
code = "E.member.definition"
*/
struct A {
  operator int() const;
};
class B {
  friend A::operator int(); // cf-fail
};
int main() { return 42; }
