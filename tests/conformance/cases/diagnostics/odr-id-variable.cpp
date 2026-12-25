/* cf-test
purpose = "Preserve the type selected by a variable template's default even if both variables have the same value."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-id-variable.cc"]
*/
using Element = int;
template<class T = Element> inline constexpr int number = 21;
inline int check() { return number<>; } // cf-fail
