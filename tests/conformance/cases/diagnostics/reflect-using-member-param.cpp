/* cf-test
purpose = "Reject direct reflection of a dependent type introduced from a base."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
template<class T> struct B : T {
  using typename T::X;
};
struct A {
  struct X {};
};
constexpr auto r = ^^B<A>::X; // cf-fail
