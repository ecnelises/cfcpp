/* cf-test
purpose = "Reject direct reflection of a type introduced in an intermediate base."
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
struct D : B {};
constexpr auto r = ^^D::X; // cf-fail
