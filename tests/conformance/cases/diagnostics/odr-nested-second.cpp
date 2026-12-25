/* cf-test
purpose = "Only an omitted suffix of a nested template-id participates in the comparison."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-second.cc"]
*/
template<class T = char, class U = signed int> struct Inner;
template<class U = Inner<long>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
