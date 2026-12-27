/* cf-test
purpose = "A namespace-scope class template specialization requires only its own specialization head."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> struct S {};
template<> template<> struct S<int> {}; // cf-fail
