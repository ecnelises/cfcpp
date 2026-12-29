/* cf-test
purpose = "Declare two functions from one type name."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
typedef int F(int);
F f, g;
int f(int n) { return n + 1; }
int g(int n) { return n + 1; }
int main() { return g(f(40)); }
