/* cf-test
purpose = "Selecting a function address in an initializer must resolve to the same entity."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-inline-pointer.cc"]
*/
static int target() { return 21; }
inline auto fn = &target; // cf-fail
