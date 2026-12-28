/* cf-test
purpose = "Reject direct reflection of a concept found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
template<class T>
concept X = true;
}
using lib::X;
constexpr auto r = ^^X; // cf-fail
