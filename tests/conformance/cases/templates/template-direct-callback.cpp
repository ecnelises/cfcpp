/* cf-test
purpose = "A function pointer parameter with a nested type list remains a declaration."
clauses = ["dcl.ambig.res", "dcl.fct"]
mode = "run"
result = 42
*/
template<class T, class U> int f(T (*)(U));
int g(int a) { return a; }
template<class T, class U> int f(T (*p)(U)) { return p(42); }
int main() { return f(g); }
