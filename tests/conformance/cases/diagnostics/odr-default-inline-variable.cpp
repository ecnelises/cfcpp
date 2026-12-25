/* cf-test
purpose = "An inline object initializer uses a function's default argument."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-inline-variable.cc"]
*/
int pick(int value = 22);
inline int result = pick(); // cf-fail
