/* cf-test
purpose = "A default used by a nested class template-id contributes its own spelling to an inline definition."
clauses = ["basic.def.odr", "temp.param", "expr.sizeof"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-type.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
