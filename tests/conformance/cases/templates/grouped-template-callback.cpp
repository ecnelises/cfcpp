/* cf-test
purpose = "Preserve parentheses of a nested function pointer parameter."
clauses = ["dcl.meaning", "dcl.ptr"]
mode = "run"
result = 42
*/
template<class T> int(f)(int (*g)(T), T a) { return g(a); }
int plus(int n) { return n + 1; }
int main() { return f(&plus, 41); }
