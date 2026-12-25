/* cf-test
purpose = "A reachable initializer does not make a writable object usable in constant expressions."
clauses = ["expr.const", "module.import", "module.reach", "dcl.constinit"]
mode = "diagnose"
code = "E.constexpr"
units = ["units/counters.cppm"]
*/
import counters;
static_assert(meter::count == 31); // cf-fail
