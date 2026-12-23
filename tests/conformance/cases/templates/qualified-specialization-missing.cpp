/* cf-test
purpose = "Require a primary for a qualified variable specialization"
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
namespace N {}
template <> inline constexpr int N::x<int> = 42; // cf-fail
