/* cf-test
purpose = "Match the defaulted inner template-id of a nested argument list with a shared closing token."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-nested.cc"]
*/
template<class T = int> struct Box;
template<class U> struct Outer;
inline int check() { return sizeof(Outer<Box<>>*); } // cf-fail
