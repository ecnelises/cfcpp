/* cf-test
purpose = "Retain each omitted argument when two defaults are used at one call."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-third.cc"]
*/
int pick(int, int = 1, int = 2);
inline int read() { return pick(40); } // cf-fail
