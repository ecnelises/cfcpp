/* cf-test
purpose = "Equal initializer tokens do not excuse a different value of an internal integral constant."
clauses = ["basic.def.odr", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-inline-read.cc"]
*/
constexpr int value = 21;
inline int copy = value; // cf-fail
