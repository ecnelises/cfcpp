/* cf-test
purpose = "Distinguish members of different granting specializations."
clauses = ["class.friend", "temp.variadic", "class.access.general"]
mode = "diagnose"
code = "E.member.access"
years = [26]
*/
template <class... T> class X {
  friend T...;
  int n = 42;
};
struct A;
struct B {
  static int f(X<A> x) { return x.n; } // cf-fail
};
