/* cf-test
purpose = "Retain a later use of a default after an explicit call has already formed the same specialization."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-cached.cc"]
*/
template<int N = 21> int query();
inline int check() { return query<21>() + query<>(); } // cf-fail
