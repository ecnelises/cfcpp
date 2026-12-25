/* cf-test
purpose = "Compare the type bound to a class default when the surrounding expression has the same value."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-id-class-bound.cc"]
*/
using Element = int;
template<class T = Element> struct Box;
inline int check() { return sizeof(Box<>*); } // cf-fail
