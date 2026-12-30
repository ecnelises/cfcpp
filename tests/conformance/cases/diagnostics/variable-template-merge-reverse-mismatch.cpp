/* cf-test
purpose = "A later extern declaration cannot change the defined type."
clauses = ["temp.decls", "dcl.stc"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> long v = 42;
template<class U> extern int v; // cf-fail
int main() { return v<int>; }
