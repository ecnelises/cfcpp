/* cf-test
purpose = "Detect incompatible member offsets even when size and alignment match."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "diagnose"
code = "E.odr.layout"
units = ["units/odr-layout-offset.cc"]
*/
struct Pair {char tag; short s; int n;}; // cf-fail
