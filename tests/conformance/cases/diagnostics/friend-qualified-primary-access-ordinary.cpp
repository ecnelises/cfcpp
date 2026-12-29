/* cf-test
purpose = "An ordinary friend declaration must have access to its target."
clauses = ["class.friend"]
mode = "diagnose"
code = "E.member.access"
*/
class A {
  int f();
};
class X {
  friend int A::f(); // cf-fail
};
int main() { return 42; }
