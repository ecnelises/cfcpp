/* cf-test
purpose = "An omitted argument from a macro expansion and a written explicit argument have separate source occurrences."
clauses = ["basic.def.odr", "temp.param"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-id-macro.cc"]
*/
template<int V = 20+1> struct Box;
#define SIZE(V) sizeof(Box<V>*)
inline int check() { return SIZE(21) + SIZE(); } // cf-fail
