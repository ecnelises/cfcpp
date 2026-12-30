/* cf-test
purpose = "Two extern declarations must agree even without a definition."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v;
template<class U> extern long v; // cf-fail
int main() { return 42; }
