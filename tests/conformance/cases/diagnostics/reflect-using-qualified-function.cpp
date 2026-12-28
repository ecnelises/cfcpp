/* cf-test
purpose = "Reject direct reflection of a qualified function name found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
int x();
}
namespace api {
using lib::x;
}
constexpr auto r = ^^api::x; // cf-fail
