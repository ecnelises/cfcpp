/* cf-test
purpose = "The expression forming an integer template argument can use defaults of its own."
clauses = ["basic.def.odr", "temp.param", "expr.sizeof"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-constant.cc"]
*/
template<class T = signed int> struct Inner;
template<int N = sizeof(Inner<>*)> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
