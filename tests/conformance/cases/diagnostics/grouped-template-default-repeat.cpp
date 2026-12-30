/* cf-test
purpose = "Reject a repeated default argument across equivalent function template declarations."
clauses = ["temp.fct", "dcl.fct.default"]
mode = "diagnose"
code = "E.template.redecl"
*/
template<class T> T(f)(T x = 1);
template<class T> T f(T x = 42) { return x; } // cf-fail
int main() { return f<int>(); }
