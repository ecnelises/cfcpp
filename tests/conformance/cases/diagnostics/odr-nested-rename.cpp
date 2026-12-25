/* cf-test
purpose = "A default inherited from a forward declaration retains the occurrence before a template parameter is renamed."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-rename.cc"]
*/
template<class T, class U = signed int> struct Inner;
template<class T, class U = Inner<T>> struct Outer; // cf-fail
template<class A, class B> struct Outer { int x; };
inline int check() { return sizeof(Outer<long>); }
