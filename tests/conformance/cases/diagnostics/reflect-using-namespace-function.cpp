/* cf-test
purpose = "Reject direct reflection of a function found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
int x();
}
using lib::x;
constexpr auto r = ^^x; // cf-fail
