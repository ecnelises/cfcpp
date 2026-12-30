/* cf-test
purpose = "Adjust a bounded array parameter to a pointer."
clauses = ["dcl.array", "dcl.fct"]
mode = "run"
result = 42
*/
struct S;
void f(S a[2]);
int main() { return 42; }
