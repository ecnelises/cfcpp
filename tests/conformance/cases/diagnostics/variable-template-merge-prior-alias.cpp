/* cf-test
purpose = "A variable template cannot redeclare an alias template."
clauses = ["temp.decls", "temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> using v = T;
template<class T> constexpr int v = 42; // cf-fail
int main() { return 42; }
