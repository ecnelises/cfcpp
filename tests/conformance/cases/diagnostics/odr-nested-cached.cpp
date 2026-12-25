/* cf-test
purpose = "Using an explicit specialization first cannot suppress a later nested default."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-cached.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<Inner<int>>*) + sizeof(Outer<>*); }
