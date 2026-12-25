/* cf-test
purpose = "An inline class member definition uses a different default argument."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-member.cc"]
*/
int pick(int value = 22);
struct Reader { int read() { return pick(); } }; // cf-fail
