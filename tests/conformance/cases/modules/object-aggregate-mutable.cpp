/* cf-test
purpose = "A constant aggregate imported from another module cannot supply the value of a mutable member in a static assertion."
clauses = ["module.reach", "expr.const"]
mode = "diagnose"
code = "E.constexpr"
units = ["units/readings.cppm"]
*/
import readings;
static_assert(reading.cache == 0); // cf-fail
