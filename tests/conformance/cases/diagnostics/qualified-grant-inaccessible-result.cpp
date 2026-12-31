/* cf-test
purpose = "Check access to the conversion function."
clauses = ["class.conv.fct", "class.access"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  operator int();
};
class B {
  friend A::operator int(); // cf-fail
};
int main() { return 42; }
