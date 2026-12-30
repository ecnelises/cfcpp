/* cf-test
purpose = "A variable template cannot redeclare a class template."
clauses = ["temp.decls", "temp.class"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> struct v {};
template<class T> constexpr int v = 42; // cf-fail
int main() { return 42; }
