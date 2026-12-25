/* cf-test
purpose = "Inspect a template default argument at the point a specialization is called."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-specialization.cc"]
*/
template<class T> int pick(T, int = 2);
inline int read() { return pick(40); } // cf-fail
