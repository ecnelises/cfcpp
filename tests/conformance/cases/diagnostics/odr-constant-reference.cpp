/* cf-test
purpose = "An inline function cannot return references to different internal constants."
clauses = ["basic.def.odr", "basic.link"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-constant-reference.cc"]
*/
static const int n = 21;
inline const int &read() { return n; } // cf-fail
