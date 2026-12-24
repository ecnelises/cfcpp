/* cf-test
purpose = "Deny access after an empty friend expansion."
clauses = ["class.friend", "temp.variadic", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct C {
  static int f(X<> x) { return x.n; } // cf-fail
};
