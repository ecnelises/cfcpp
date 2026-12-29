/* cf-test
purpose = "Initialize a variable after two function declarators."
clauses = ["dcl.decl"]
mode = "run"
result = 42
*/
int f(int), g(int), n = 40;
int f(int x) { return x + 1; }
int g(int x) { return x + 1; }
int main() { return g(f(n)); }
