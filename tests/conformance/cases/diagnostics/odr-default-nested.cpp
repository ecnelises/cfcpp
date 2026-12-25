/* cf-test
purpose = "Check omitted arguments recursively through another default argument."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-nested.cc"]
*/
int pick(int value = 22);
int outer(int v = pick()); // cf-fail
inline int read() { return outer(); }
