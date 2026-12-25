/* cf-test
purpose = "The second omitted argument of a class template can differ despite identical explicit first arguments."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-second.cc"]
*/
template<class T, class U = T, int Count = 2 + 1> struct Box;
inline int check() { return sizeof(Box<long>*); } // cf-fail
