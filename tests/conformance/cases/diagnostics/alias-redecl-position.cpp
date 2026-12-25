/* cf-test
purpose = "Reusing parameter spellings in a different order cannot change an alias result"
clauses = ["temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class A, class B> using Pick = A;
template<class B, class A> using Pick = A; // cf-fail
