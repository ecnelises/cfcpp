/* cf-test
purpose = "Reject direct reflection of an alias template found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T> using X = T;
}
using lib::X;
constexpr auto r = ^^X; // cf-fail
