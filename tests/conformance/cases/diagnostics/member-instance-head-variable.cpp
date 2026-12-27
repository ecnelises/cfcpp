/* cf-test
purpose = "A namespace-scope variable template specialization cannot acquire a second specialization head."
clauses = ["temp.expl.spec"]
mode = "diagnose"
code = "E.template.specialization"
*/
template<class T> int value = 0;
template<> template<> int value<int> = 1; // cf-fail
