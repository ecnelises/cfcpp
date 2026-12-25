/* cf-test
purpose = "A name in a default erased by the inner alias still has to bind consistently."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-nested-binding.cc"]
*/
using Element = long;
template<class T = Element> using Erase = int;
template<class U = Erase<>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
