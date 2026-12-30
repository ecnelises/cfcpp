/* cf-test
purpose = "An ordinary object cannot take an existing variable template name."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 42;
int v = 22; // cf-fail
int main() { return 42; }
