/* cf-test
purpose = "Require an initializer to deduce a placeholder."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> constexpr auto x; // cf-fail
int main() { return 42; }
