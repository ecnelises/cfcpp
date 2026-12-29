/* cf-test
purpose = "Deduce a nested function pointer type with a void alias."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
using V = void;
template<class T> int f(T (*)(V)) { return T(42); }
int g() { return 41; }
int main() { return f(&g); }
