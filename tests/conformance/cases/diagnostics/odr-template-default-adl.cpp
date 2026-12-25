/* cf-test
purpose = "An argument-dependent candidate brings the defaults of the chosen template into the inline definition."
clauses = ["basic.def.odr", "temp.param", "basic.lookup.argdep"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-adl.cc"]
*/
namespace N {
struct Tag {};
template<class T, int N = 21> int query(T);
}
inline int check(N::Tag t) { return query(t); } // cf-fail
