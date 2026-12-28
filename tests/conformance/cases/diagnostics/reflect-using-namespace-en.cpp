/* cf-test
purpose = "Reject direct reflection of a scoped enumerator found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
enum class X { x };
}
using lib::X::x;
constexpr auto r = ^^x; // cf-fail
