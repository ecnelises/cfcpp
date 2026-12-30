/* cf-test
purpose = "A constexpr definition cannot introduce const on a previous non-const object."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern int v;
template<class T> constexpr int v = 42; // cf-fail
int main() { return 42; }
