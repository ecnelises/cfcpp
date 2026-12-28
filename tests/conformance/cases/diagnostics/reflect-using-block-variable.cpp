/* cf-test
purpose = "Reject direct reflection of an object introduced into block scope."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
int x;
}
void test() {
  using lib::x;
  constexpr auto r = ^^x; // cf-fail
}
