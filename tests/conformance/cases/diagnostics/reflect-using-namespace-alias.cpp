/* cf-test
purpose = "Reject direct reflection of a type alias found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
using X = int;
}
using lib::X;
constexpr auto r = ^^X; // cf-fail
