/* cf-test
purpose = "Reject direct reflection of a block-scope using-declaration for a type alias."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
using X = int;
}
void test() {
  using lib::X;
  constexpr auto r = ^^X; // cf-fail
}
