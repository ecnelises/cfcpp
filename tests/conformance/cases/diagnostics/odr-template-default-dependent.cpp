/* cf-test
purpose = "A dependent default can yield a different template argument in two definitions of the calling template."
clauses = ["basic.def.odr", "temp.param", "temp.dep.candidate"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-template-default-dependent.cc"]
*/
constexpr int size(long) { return 2; }
template<class T, int N = size(T{})> int query(T);
template<class T> int check(T x) { return query(x); } // cf-fail
int right(){return check(0);}
