/* cf-test
purpose = "A definition cannot change long to int."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern long v;
template<class U> int v = 42; // cf-fail
int main() { return 42; }
