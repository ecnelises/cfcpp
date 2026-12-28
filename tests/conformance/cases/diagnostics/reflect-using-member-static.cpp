/* cf-test
purpose = "Reject direct reflection of a static data member introduced from a base."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
struct A {
  static int x;
};
struct B : A {
  using A::x;
};
constexpr auto r = ^^B::x; // cf-fail
