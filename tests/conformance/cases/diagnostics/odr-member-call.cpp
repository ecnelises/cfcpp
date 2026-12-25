/* cf-test
purpose = "A call in an in-class member definition cannot target different internal functions."
clauses = ["basic.def.odr", "class.mem"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-member-call.cc"]
*/
static int seed() { return 21; }
struct X { int read() { return seed(); } }; // cf-fail
