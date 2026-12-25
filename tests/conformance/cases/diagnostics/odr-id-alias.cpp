/* cf-test
purpose = "Substitution of an alias can erase the type argument selected through a default."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-id-alias.cc"]
*/
using Element = long;
template<class T = Element> using Erase = int;
inline Erase<> check() { return 21; } // cf-fail
