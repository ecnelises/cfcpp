/* cf-test
purpose = "A non-constexpr const double outside the evaluation cannot supply a constant value."
clauses = ["expr.const"]
mode = "diagnose"
code = "E.constexpr"
*/
const double value = 42.0;
static_assert(value == 42.0); // cf-fail
