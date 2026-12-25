/* cf-test
purpose = "Corresponding inline calls use the same default argument tokens."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-number.cc"]
*/
int pick(int value = 22);
inline int read() { return pick(); } // cf-fail
