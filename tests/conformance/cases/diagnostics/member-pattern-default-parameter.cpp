/* cf-test
purpose = "Reject an elaborated type parameter in a default argument."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T, class U = class T> struct X {}; // cf-fail
int main() { return 42; }
