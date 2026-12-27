/* cf-test
purpose = "A non-template member of a class template specialization does not introduce another specialization head."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S { int f(T n) { return n; } };
template<> template<> int S<int>::f(int n) { return n; } // cf-fail
