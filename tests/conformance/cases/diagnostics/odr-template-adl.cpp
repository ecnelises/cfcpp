/* cf-test
purpose = "Identical specializations cannot use distinct internal functions via argument-dependent lookup."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-template-adl.cc"]
*/
namespace lib { struct X {}; }
template<class T> int get(T n) { return pick(n); } // cf-fail
namespace lib { static int pick(X) { return 21; } }
int test() { return get(lib::X{}); }
