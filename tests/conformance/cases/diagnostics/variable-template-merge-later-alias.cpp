/* cf-test
purpose = "An alias template cannot redeclare a variable template."
clauses = ["temp.decls", "temp.alias"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 42;
template<class T> using v = T; // cf-fail
int main() { return 42; }
