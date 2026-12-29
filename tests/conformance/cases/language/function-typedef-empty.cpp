/* cf-test
purpose = "Redeclare a function with no parameters using an empty parameter list."
clauses = ["dcl.fct"]
mode = "run"
result = 42
*/
typedef int F();
F f;
int f() { return 42; }
int main() { return f(); }
