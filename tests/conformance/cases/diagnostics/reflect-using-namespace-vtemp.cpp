/* cf-test
purpose = "Reject direct reflection of a variable template found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T> inline int x = 1;
}
using lib::x;
constexpr auto r = ^^x; // cf-fail
