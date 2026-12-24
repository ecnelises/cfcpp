/* cf-test
purpose = "Keep friendship non-transitive."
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
struct A {
  friend struct C;
};
struct C {
  static int f(X x) { return x.n; } // cf-fail
};
