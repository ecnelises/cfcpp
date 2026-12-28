/* cf-test
purpose = "Reject direct reflection of a class name found through a using-declarator."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
namespace lib {
struct X {};
} // namespace lib
using lib::X;
constexpr auto r = ^^X; // cf-fail
