/* cf-test
purpose = "Select a typedef overload against a conversion."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F(int);
F f;
int f(long n) { return 0; }
int f(int n) { return n; }
int main() { return f(42); }
