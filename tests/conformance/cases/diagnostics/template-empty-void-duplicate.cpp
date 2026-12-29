/* cf-test
purpose = "Reject duplicate definitions after normalizing the parameter list."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.template.redecl"
*/
using V = void;

template<class T> int f(V) { return 42; }
template<class T> int f() { return 42; } // cf-fail
int main() { return 42; }
