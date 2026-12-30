/* cf-test
purpose = "Two constexpr definitions of the same variable template conflict."
clauses = ["basic.def.odr", "temp.decls"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> constexpr int v = 1;
template<class U> constexpr int v = 42; // cf-fail
int main() { return v<int>; }
