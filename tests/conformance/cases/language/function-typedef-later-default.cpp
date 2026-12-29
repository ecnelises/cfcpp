/* cf-test
purpose = "Add a default argument after the typedef declaration."
clauses = ["dcl.fct", "dcl.fct.default"]
mode = "run"
result = 42
*/
typedef int F(int);
F f;
int f(int n = 42);
int f(int n) { return n; }
int main() { return f(); }
