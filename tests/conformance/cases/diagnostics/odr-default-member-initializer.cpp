/* cf-test
purpose = "A default member initializer can use an omitted argument."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-member-initializer.cc"]
*/
int pick(int value = 22);
struct Reader { int value = pick(); }; // cf-fail
