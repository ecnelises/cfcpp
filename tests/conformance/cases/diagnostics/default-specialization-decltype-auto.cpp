/* cf-test
purpose = "Require an initializer for decltype(auto)."
clauses = ["temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> constexpr decltype(auto) x; // cf-fail
int main() { return 42; }
