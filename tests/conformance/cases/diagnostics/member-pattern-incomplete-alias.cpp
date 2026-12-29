/* cf-test
purpose = "Reject an alias naming a fixed incomplete result."
clauses = ["dcl.fct.def.general"]
mode = "diagnose"
code = "E.type.incomplete"
*/
struct S;
using A = S;
template<class T> A f(T x) { return {}; } // cf-fail
int main() { return 42; }
