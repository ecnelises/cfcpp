/* cf-test
purpose = "Calls in corresponding definitions cannot name different internal functions even if the functions have matching tokens."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-local-function.cc"]
*/
static int helper() { return 21; }
inline int value() { return helper(); } // cf-fail
