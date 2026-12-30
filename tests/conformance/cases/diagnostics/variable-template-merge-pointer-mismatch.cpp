/* cf-test
purpose = "Adding a pointer changes the declared type."
clauses = ["temp.decls", "dcl.ptr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern T v;
template<class T> T *v = nullptr; // cf-fail
int main() { return 42; }
