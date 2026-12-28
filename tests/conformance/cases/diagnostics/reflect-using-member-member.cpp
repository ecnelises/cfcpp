/* cf-test
purpose = "Reject direct reflection of a member function introduced from a base."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
struct A {
  int x();
};
struct B : A {
  using A::x;
};
constexpr auto r = ^^B::x; // cf-fail
