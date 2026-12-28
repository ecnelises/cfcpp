/* cf-test
purpose = "Reject direct reflection of an enumeration found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
enum class X { A };
}
using lib::X;
constexpr auto r = ^^X; // cf-fail
