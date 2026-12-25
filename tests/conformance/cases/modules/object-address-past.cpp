/* cf-test
purpose = "A constant one-past pointer supplied by another module does not permit a read."
clauses = ["module.reach", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
units = ["units/addresses.cppm"]
*/
import addresses;
static_assert(*past == 0); // cf-fail
