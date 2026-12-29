/* cf-test
purpose = "Reject a nonempty call through a fixed void parameter."
clauses = ["dcl.fct"]
mode = "diagnose"
code = "E.overload.none"
*/
using V = void;

template<class T> int f(V) { return T(42); }
int main() { return f<int>(1); } // cf-fail
