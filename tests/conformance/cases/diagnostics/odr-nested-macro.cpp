/* cf-test
purpose = "Macro expansion may repeat a source location for two occurrences inside a default."
clauses = ["basic.def.odr", "temp.param", "cpp.replace", "dcl.fct.default"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-macro.cc"]
*/
template<class T = signed int> struct Inner;
#define VALUE(T) (sizeof(T<int>*) + sizeof(T<>*))
int read(int n = VALUE(Inner)); // cf-fail
inline int check() { return read(); }
