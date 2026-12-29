/* cf-test
purpose = "Reject a template parameter as an elaborated class in a value parameter."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T, struct T *P> struct X {}; // cf-fail
int main() { return 42; }
