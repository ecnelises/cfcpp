/* cf-test
purpose = "A typed alias can erase a nested integer default after evaluating it."
clauses = ["basic.def.odr", "temp.param", "temp.alias"]
mode = "diagnose"
code = "E.odr.ifndr.default"
units = ["units/odr-nested-value.cc"]
*/
template<int N = 20 + 1> using Erase = int;
template<class U = Erase<>> struct Outer; // cf-fail
inline int check() { return sizeof(Outer<>*); }
