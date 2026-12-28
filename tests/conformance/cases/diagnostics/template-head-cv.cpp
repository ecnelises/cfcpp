/* cf-test
purpose = "The pointee type remains qualified in a constant parameter of pointer type."
clauses = ["basic.link", "temp.over.link", "temp.param"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T, const T *P> struct A;
template<class U, U *Q> struct A {}; // cf-fail
