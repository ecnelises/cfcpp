/* cf-test
purpose = "Match an empty declaration to a definition using a void alias."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T> int f();
template<class T> int f(V) { return T(42); }
int main() { return f<int>(); }
