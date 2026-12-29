/* cf-test
purpose = "Call a function template without supplying its defaulted type."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T = int> int f(V) { return T(42); }
int main() { return f(); }
