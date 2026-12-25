/* cf-test
purpose = "A written first argument leaves the second default subject to the definition comparison."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-second.cc"]
*/
template<class T, class U = int> int query();
inline int check() { return query<int>(); } // cf-fail
