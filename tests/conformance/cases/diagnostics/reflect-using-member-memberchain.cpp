/* cf-test
purpose = "Reject direct reflection of a method introduced in an intermediate base."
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
struct D : B {};
constexpr auto r = ^^D::x; // cf-fail
