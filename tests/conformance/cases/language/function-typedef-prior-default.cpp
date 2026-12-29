/* cf-test
purpose = "Preserve a default argument across a typedef redeclaration."
clauses = ["dcl.fct", "dcl.fct.default"]
mode = "run"
result = 42
*/
typedef int F(int);
int f(int n = 42);
F f;
int f(int n) { return n; }
int main() { return f(); }
