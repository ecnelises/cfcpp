/* cf-test
purpose = "Follow a default argument inherited from an earlier declaration."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-redecl.cc"]
*/
int pick(int value = 22);
int pick(int);
inline int read() { return pick(); } // cf-fail
