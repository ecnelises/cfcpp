/* cf-test
purpose = "An equal evaluated value does not erase a different default argument token sequence."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-equivalent.cc"]
*/
int pick(int value = 40 + 2);
inline int read() { return pick(); } // cf-fail
