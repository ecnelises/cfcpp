/* cf-test
purpose = "Initialize a pointer with a function declared earlier in the list."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
typedef int F(int);
F f, *p = f;
int f(int n) { return n; }
int main() { return p(42); }
