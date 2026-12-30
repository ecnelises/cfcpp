/* cf-test
purpose = "A class template cannot redeclare a variable template."
clauses = ["temp.decls", "temp.class"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> int v = 42;
template<class T> struct v {}; // cf-fail
int main() { return 42; }
