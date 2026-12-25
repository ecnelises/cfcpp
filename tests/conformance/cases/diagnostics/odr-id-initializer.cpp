/* cf-test
purpose = "Match the use inside the correct init-declarator when an earlier object omits it."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-initializer.cc"]
*/
template<class T = signed int> struct Box;
inline int first = 1,
           second = sizeof(Box<>*); // cf-fail
