/* cf-test
purpose = "Disallow a qualified conversion definition in a friend declaration."
clauses = ["class.conv.fct", "class.friend"]
mode = "diagnose"
code = "E.friend.definition"
*/
struct A {
  operator int();
};
class B {
  friend A::operator int() { return 42; } // cf-fail
};
int main() { return 42; }
