/* cf-test
purpose = "Parentheses in an omitted argument still count as tokens."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-parentheses.cc"]
*/
int pick(int value = (42));
inline int read() { return pick(); } // cf-fail
