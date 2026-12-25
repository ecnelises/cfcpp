/* cf-test
purpose = "The default initializer of a data member cannot bind different internal functions."
clauses = ["basic.def.odr", "class.mem"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-member-initializer.cc"]
*/
static int seed() { return 21; }
struct X { int value = seed(); }; // cf-fail
