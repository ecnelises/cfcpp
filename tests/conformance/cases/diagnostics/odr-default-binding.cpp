/* cf-test
purpose = "Different tokens are detectable even if their expression trees have different numbers of references."
clauses = ["basic.def.odr", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-default-binding.cc"]
*/
int constant();
int pick(int value = constant());
inline int read() { return pick(); } // cf-fail
