/* cf-test
purpose = "Match a declaration using a void alias to a definition with no parameters."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T> int f(V);
template<class T> int f() { return T(42); }
int main() { return f<int>(); }
