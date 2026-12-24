/* cf-test
purpose = "Ignore a reference even when its referred type is a class."
clauses = ["class.friend", "temp.variadic", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct A {
  static int f(X<A &> x) { return x.n; } // cf-fail
};
