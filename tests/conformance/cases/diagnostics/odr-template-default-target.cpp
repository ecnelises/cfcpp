/* cf-test
purpose = "Calls inside corresponding dependent defaults must bind to the same function even when they yield equal values."
clauses = ["basic.def.odr", "temp.param", "temp.dep.candidate"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-template-default-target.cc"]
*/
constexpr int size(long) { return 42; }
template<class T, int N = size(T{})> int query(T); // cf-fail
inline int check() { return query(0); }
