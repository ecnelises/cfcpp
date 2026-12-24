/* cf-test
purpose = "Check access for a private nested type used as a friend."
clauses = ["class.friend", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
class A {
  struct Y;
};
class X {
  friend int, A::Y; // cf-fail
};
