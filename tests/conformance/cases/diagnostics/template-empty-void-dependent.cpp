/* cf-test
purpose = "Reject a dependent identity alias instantiated with void."
clauses = ["temp.alias", "dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
template<class T> using V = T;

template<class T> int f(V<T>) { return 42; }
int main() { return f<void>(); } // cf-fail
