/* cf-test
purpose = "A dependent call in the same specialization cannot select distinct overloads at instantiation."
clauses = ["basic.def.odr", "temp.pre"]
mode = "diagnose"
code = "E.odr.ifndr.lookup"
units = ["units/odr-template-dependent-call.cc"]
*/
int pick(long n) { return int(n); }
template<class T> int get(T n) { return pick(n); } // cf-fail
int test() { return get(21); }
