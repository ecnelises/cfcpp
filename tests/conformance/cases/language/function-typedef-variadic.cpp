/* cf-test
purpose = "Retain the ellipsis when redeclaring a variadic function."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int, ...);
F f;
int f(int n, ...) { return n; }
int main() { return f(42, 0); }
