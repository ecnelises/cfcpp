/* cf-test
purpose = "Reject direct reflection of a type introduced from a base."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
struct A {
  struct X {};
};
struct B : A {
  using A::X;
};
constexpr auto r = ^^B::X; // cf-fail
