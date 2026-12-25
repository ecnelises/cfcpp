/* cf-test
purpose = "Instantiation of a variable template consumes the default of a nested class template-id."
clauses = ["basic.def.odr", "temp.param", "temp.inst"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-variable.cc"]
*/
template<class T = signed int> struct Inner;
template<class T = Inner<>> inline constexpr int value = 21; // cf-fail
inline int check() { return value<>; }
