/* cf-test
purpose = "Deny private access to a class outside the friend list."
clauses = ["class.friend", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
struct A;
struct B;
class X {
  friend A, B;
  int n = 42;
};
struct C {
  static int f(X x) { return x.n; } // cf-fail
};
