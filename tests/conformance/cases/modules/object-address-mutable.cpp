/* cf-test
purpose = "A reference with a constant binding to a writable imported integer does not supply a constant integer value."
clauses = ["module.reach", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
units = ["units/addresses.cppm"]
*/
import addresses;
static_assert(current == 40); // cf-fail
