/* cf-test
purpose = "A dependent call can choose the same target while using different defaults."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-dependent.cc"]
*/
int pick(int, int extra = 2);
template<class T> int read(T x) { return pick(x); } // cf-fail
int second() { return read(0); }
