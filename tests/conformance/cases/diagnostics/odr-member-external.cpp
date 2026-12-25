/* cf-test
purpose = "An out-of-class inline member definition cannot change while its class definition stays identical."
clauses = ["basic.def.odr", "class.mem"]
mode = "diagnose"
code = "E.odr.ifndr.tokens"
units = ["units/odr-member-external.cc"]
*/
struct X { int read(); };
inline int X::read() { return 22; } // cf-fail
