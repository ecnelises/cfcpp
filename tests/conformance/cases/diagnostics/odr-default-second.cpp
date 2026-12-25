/* cf-test
purpose = "Match the parameter slot after the explicitly supplied argument."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-second.cc"]
*/
int pick(int, int value = 2);
inline int read() { return pick(40); } // cf-fail
