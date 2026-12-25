/* cf-test
purpose = "A full class specialization has to supply all required arguments of the primary."
clauses = ["temp.expl.spec", "temp.arg"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T, class U> struct X;
template<> struct X<int> {}; // cf-fail
