/* cf-test
purpose = "Reject an elaborated parameter type naming a template parameter."
clauses = ["dcl.type.elab"]
mode = "diagnose"
code = "E.type.elaborated"
*/
template<class T> void f(class T &); // cf-fail
int main() { return 42; }
