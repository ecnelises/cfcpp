/* cf-test
purpose = "Parameter renaming during redeclaration matching must preserve the original spelling of a default."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-renamed.cc"]
*/
template<class X, class U = X> struct Box;
template<class T, class V> struct Box { char c; };
inline int check() { return sizeof(Box<int>); } // cf-fail
