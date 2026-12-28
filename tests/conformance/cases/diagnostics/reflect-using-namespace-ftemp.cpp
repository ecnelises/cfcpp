/* cf-test
purpose = "Reject direct reflection of a function template found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T> int x(T);
}
using lib::x;
constexpr auto r = ^^x; // cf-fail
