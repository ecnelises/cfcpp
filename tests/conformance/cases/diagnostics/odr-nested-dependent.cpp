/* cf-test
purpose = "A type argument deduced on a call contributes to a class template-id written in the next default."
clauses = ["basic.def.odr", "temp.param", "temp.deduct.call"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-dependent.cc"]
*/
template<class T, int N = 20 + 1> struct Inner;
template<class T, class U = Inner<T>> int read(T); // cf-fail
inline int check() { return read(1); }
