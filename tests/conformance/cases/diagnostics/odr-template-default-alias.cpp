/* cf-test
purpose = "Identically spelled default template arguments must bind to the same type."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-template-default-alias.cc"]
*/
using Element = long;
template<class T = Element> int query();
inline int check() { return query<>(); } // cf-fail
