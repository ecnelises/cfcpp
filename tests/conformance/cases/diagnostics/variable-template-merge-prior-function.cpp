/* cf-test
purpose = "A variable template cannot redeclare a function template."
clauses = ["temp.decls", "temp.over.link"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v(T x) { return x; }
template<class T> constexpr int v = 42; // cf-fail
int main() { return 42; }
