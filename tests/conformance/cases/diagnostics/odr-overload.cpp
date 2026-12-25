/* cf-test
purpose = "Corresponding calls must name the same entity after overload resolution."
clauses = ["basic.def.odr", "basic.scope"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-overload.cc"]
*/
int get(long);
inline int run() { return get(0); } // cf-fail
