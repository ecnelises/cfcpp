/* cf-test
purpose = "An inline initializer must call the same entity even when both callees give the same result."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-inline-call.cc"]
*/
static int seed() { return 21; }
inline int number = seed(); // cf-fail
