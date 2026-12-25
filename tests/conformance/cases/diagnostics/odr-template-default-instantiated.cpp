/* cf-test
purpose = "A function template definition can refer to an unused default until the selected body is instantiated."
clauses = ["basic.def.odr", "temp.param", "temp.inst"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-template-default-instantiated.cc"]
*/
template<class U = unsigned> int query(U);
template<int N = 3> int query();
template<class T> int check(T) { return query<>(); } // cf-fail
int right(){return check(0);}
