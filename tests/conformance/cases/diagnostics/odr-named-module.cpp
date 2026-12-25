/* cf-test
purpose = "Even identical definitions of a function attached to a named module cannot appear in two implementation units."
clauses = ["basic.def.odr", "module.unit"]
mode = "diagnose"
code = "E.odr.ifndr.module"
units = ["units/odr-interface.cppm","units/odr-named-module.cc"]
*/
module sample;
inline int one() { return 1; } // cf-fail
