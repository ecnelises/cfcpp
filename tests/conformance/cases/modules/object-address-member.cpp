/* cf-test
purpose = "A pointer to a member of an array element retains its subobject bound across an import."
clauses = ["module.reach", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
units = ["units/addresses.cppm"]
*/
import addresses;
static_assert(field[1] == 4); // cf-fail
