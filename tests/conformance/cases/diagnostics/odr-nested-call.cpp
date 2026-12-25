/* cf-test
purpose = "An ordinary default argument can contain a template-id whose defaults disappear during folding."
clauses = ["basic.def.odr", "temp.param", "dcl.fct.default", "expr.sizeof"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-call.cc"]
*/
template<class T = signed int> struct Inner;
int read(int n = sizeof(Inner<>*)); // cf-fail
inline int check() { return read(); }
