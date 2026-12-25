/* cf-test
purpose = "A return type alias in corresponding function definitions must denote the same type."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.type"
units = ["units/odr-different-return.cc"]
*/
using Value = long;
inline Value value() { return 1; } // cf-fail
