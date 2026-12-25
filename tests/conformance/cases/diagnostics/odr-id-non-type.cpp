/* cf-test
purpose = "Equal values reached by distinct expressions remain different default template arguments."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-non-type.cc"]
*/
template<int V = 42> struct Box;
inline int check() { return sizeof(Box<>*); } // cf-fail
