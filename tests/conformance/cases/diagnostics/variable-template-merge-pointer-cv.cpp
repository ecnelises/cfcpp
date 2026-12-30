/* cf-test
purpose = "A pointer to const is distinct from a const pointer."
clauses = ["temp.decls", "dcl.type.cv"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> extern const T *v;
template<class U> constexpr U *v = nullptr; // cf-fail
int main() { return 42; }
