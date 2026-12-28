/* cf-test
purpose = "Reject direct reflection of a template introduced into block scope."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T> struct X {};
} // namespace lib
void test() {
  using lib::X;
  constexpr auto r = ^^X; // cf-fail
}
