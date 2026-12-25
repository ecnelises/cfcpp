/* cf-test
purpose = "A nested template default can enter the initializer of an inline variable."
clauses = ["basic.def.odr", "temp.param", "dcl.inline"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-object.cc"]
*/
template<class T = signed int> struct Inner;
template<class U = Inner<>> struct Outer; // cf-fail
inline int value = sizeof(Outer<>*);
