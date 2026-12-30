/* cf-test
purpose = "A non-defining extern variable template declaration cannot be constexpr."
clauses = ["temp.decls", "dcl.constexpr"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern constexpr int v; // cf-fail
int main() { return 42; }
