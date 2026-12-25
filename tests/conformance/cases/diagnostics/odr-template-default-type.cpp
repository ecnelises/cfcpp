/* cf-test
purpose = "A default template type with different tokens can still yield the same specialization."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-type.cc"]
*/
using Element = int;
template<class T = int> int query();
inline int check() { return query<>(); } // cf-fail
