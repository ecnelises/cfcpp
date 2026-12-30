/* cf-test
purpose = "A variable template cannot share a namespace name with an ordinary object."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
int v = 22;
template<class T> int v = 42; // cf-fail
int main() { return 42; }
