/* cf-test
purpose = "Two expressions that produce the same default constant template argument still need matching tokens."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-value.cc"]
*/
template<int N = 42> int query();
inline int check() { return query<>(); } // cf-fail
