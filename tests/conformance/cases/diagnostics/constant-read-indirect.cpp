/* cf-test
purpose = "Reject an indirect read of an ordinary const floating object through a constexpr reference."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
const double value = 42.0;
constexpr const double &alias = value;
static_assert(alias == 42.0); // cf-fail
