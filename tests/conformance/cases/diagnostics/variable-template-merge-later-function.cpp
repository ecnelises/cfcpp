/* cf-test
purpose = "A function template cannot redeclare a variable template."
clauses = ["temp.decls", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 42;
template<class T> int v(T x) { return x; } // cf-fail
int main() { return 42; }
