/* cf-test
purpose = "Compare default argument tokens after preprocessing."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-macro.cc"]
*/
#define N 22
int pick(int value = N);
inline int read() { return pick(); } // cf-fail
