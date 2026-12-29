/* cf-test
purpose = "A void alias cannot follow an ordinary parameter."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
using V = void;

template<class T> int f(T, V) { return 42; }
int main() { return f<int>(0); } // cf-fail
