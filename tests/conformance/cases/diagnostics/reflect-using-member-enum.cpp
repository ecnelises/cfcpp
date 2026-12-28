/* cf-test
purpose = "Reject direct reflection of a name introduced by using enum."
clauses = ["expr.reflect", "namespace.udecl"]
years = [26]
mode = "diagnose"
code = "E.reflect.using"
*/
enum class E { x };
using enum E;
constexpr auto r = ^^x; // cf-fail
