/* cf-test
purpose = "A class template-id consumes its default in sizeof even if the specialization remains incomplete."
clauses = ["basic.def.odr", "temp.param", "expr.sizeof"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-class.cc"]
*/
template<class T = signed int> struct Box;
inline int check() { return sizeof(Box<>*); } // cf-fail
