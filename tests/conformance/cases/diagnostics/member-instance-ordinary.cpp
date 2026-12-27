/* cf-test
purpose = "An ordinary member of an ordinary class does not supply a primary for an explicit specialization."
clauses = ["temp.expl.spec", "temp.deduct.decl"]
mode = "diagnose"
code = "E.template.specialization"
*/
struct S { int f(int); };
template<> int S::f(int x) { return x; } // cf-fail
