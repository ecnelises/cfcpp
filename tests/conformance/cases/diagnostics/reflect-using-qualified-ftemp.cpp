/* cf-test
purpose = "Reject direct reflection of a qualified function template name found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T> int x(T);
}
namespace api {
using lib::x;
}
constexpr auto r = ^^api::x; // cf-fail
