/* cf-test
purpose = "Compare omitted arguments of calls inside corresponding instantiated functions."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-template.cc"]
*/
int pick(int value = 22);
template<class T> int read(T) { return pick(); } // cf-fail
int second() { return read(0); }
