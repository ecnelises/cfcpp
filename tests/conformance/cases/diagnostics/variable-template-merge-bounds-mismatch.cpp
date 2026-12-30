/* cf-test
purpose = "Reject conflicting explicit bounds even when the specialization is unused."
clauses = ["dcl.array", "temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern T v[1];
template<class T> T v[2] = {1, 2}; // cf-fail
int main() { return 42; }
