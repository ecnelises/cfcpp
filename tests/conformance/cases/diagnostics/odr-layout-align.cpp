/* cf-test
purpose = "Equal class sizes can still have different alignment requirements."
clauses = ["basic.def.odr", "cpp.pragma"]
mode = "diagnose"
code = "E.odr.layout"
units = ["units/odr-layout-align.cc"]
*/
struct Word { int n; }; // cf-fail
