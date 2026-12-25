/* cf-test
purpose = "An alias in an inline variable definition must denote the same declared type."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.type"
units = ["units/odr-inline-type.cc"]
*/
using Count = long;
inline Count total = 0; // cf-fail
