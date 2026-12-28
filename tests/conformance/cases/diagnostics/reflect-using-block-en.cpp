/* cf-test
purpose = "Reject direct reflection of an enumerator introduced into block scope."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
enum class X { x };
}
void test() {
  using lib::X::x;
  constexpr auto r = ^^x; // cf-fail
}
